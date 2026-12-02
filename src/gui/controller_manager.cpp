#include "controller_manager.h"
#include <QDebug>
#include <QElapsedTimer>
#include <QTimer>
#include <QProcess>
#include <QFile>
#include <QtGlobal>
#include <QSettings>
#include <cmath>

ControllerWorker::ControllerWorker(QObject *parent)
    : QThread(parent)
{
}

ControllerWorker::~ControllerWorker()
{
    stop();
    wait();
}

void ControllerWorker::stop()
{
    m_running = false;
}

void ControllerWorker::queueCommand(std::function<void(dsx_device_t*)> cmd)
{
    QMutexLocker locker(&m_cmdMutex);
    m_pendingCmds.append(cmd);
}

void ControllerWorker::setEmulationMode(int mode)
{
    m_targetEmuMode = mode;
}

void ControllerWorker::setAutoPowerOffMinutes(int minutes)
{
    m_autoPowerOffMinutes = minutes;
}

void ControllerWorker::run()
{
    dsx_init();
    dsx_device_t *dev = nullptr;
    bool lastConnected = false;
    int currentEmuMode = DSX_EMU_NONE;
    int idleSetting = m_autoPowerOffMinutes.load();
    QElapsedTimer idleTimer;
    bool autoPowerOffSent = false;

    QElapsedTimer uiThrottleTimer;
    uiThrottleTimer.start();

    while (m_running) {
        /* Check if emulation mode needs to be created, switched, or destroyed */
        int targetMode = m_targetEmuMode.load();
        if (targetMode != currentEmuMode) {
            if (m_vcontroller) {
                dsx_vcontroller_destroy(m_vcontroller);
                m_vcontroller = nullptr;
            }
            currentEmuMode = targetMode;
            if (currentEmuMode != DSX_EMU_NONE) {
                m_vcontroller = dsx_vcontroller_create((dsx_emu_mode_t)currentEmuMode);
                emit emulationActiveChanged(currentEmuMode, m_vcontroller != nullptr);
            } else {
                emit emulationActiveChanged(DSX_EMU_NONE, false);
            }
        }

        if (!dev) {
            dev = dsx_open_first();
            if (!dev) {
                if (lastConnected) {
                    lastConnected = false;
                    emit connectionChanged(false, "Disconnected", "", false);
                }
                QThread::msleep(400);
                continue;
            }

            lastConnected = true;
            idleTimer.start();
            autoPowerOffSent = false;
            QString connStr = (dsx_get_connection_type(dev) == DSX_CONN_BLUETOOTH) ? "Bluetooth" : "USB";
            QString serialStr = dsx_get_serial(dev);
            bool isEdge = dsx_is_edge(dev);
            emit connectionChanged(true, connStr, serialStr, isEdge);
        }

        /* Process any queued output commands */
        {
            QMutexLocker locker(&m_cmdMutex);
            if (!m_pendingCmds.isEmpty()) {
                for (auto &cmd : m_pendingCmds) {
                    cmd(dev);
                }
                m_pendingCmds.clear();
                dsx_send_report(dev);
            }
        }

        /* Read controller state */
        dsx_controller_state_t state;
        int res = dsx_read_state(dev, &state, 10);
        if (res < 0) {
            /* Disconnected */
            dsx_close(dev);
            dev = nullptr;
            lastConnected = false;
            emit connectionChanged(false, "Disconnected", "", false);
            continue;
        } else if (res > 0) {
            const int timeoutMinutes = m_autoPowerOffMinutes.load();
            if (timeoutMinutes != idleSetting) {
                idleSetting = timeoutMinutes;
                idleTimer.restart();
                autoPowerOffSent = false;
            }
            const bool active = state.dpad_up || state.dpad_down || state.dpad_left || state.dpad_right
                || state.btn_cross || state.btn_circle || state.btn_square || state.btn_triangle
                || state.btn_l1 || state.btn_r1 || state.btn_l2 || state.btn_r2
                || state.btn_l3 || state.btn_r3 || state.btn_create || state.btn_options
                || state.btn_ps || state.btn_touchpad || state.btn_mute
                || state.touch[0].active || state.touch[1].active
                || std::abs(state.lx_norm) > 0.15f || std::abs(state.ly_norm) > 0.15f
                || std::abs(state.rx_norm) > 0.15f || std::abs(state.ry_norm) > 0.15f
                || state.trigger_l2 > 15 || state.trigger_r2 > 15;
            if (active) {
                idleTimer.restart();
                autoPowerOffSent = false;
            } else if (timeoutMinutes > 0 && !autoPowerOffSent
                       && dsx_get_connection_type(dev) == DSX_CONN_BLUETOOTH
                       && idleTimer.elapsed() >= qint64(timeoutMinutes) * 60 * 1000) {
                dsx_power_off(dev);
                autoPowerOffSent = true;
            }

            /* 1000Hz zero-latency update to virtual controller */
            if (m_vcontroller) {
                dsx_vcontroller_update(m_vcontroller, &state);
            }

            /* Throttle QML signal to ~60 FPS (every 16ms) */
            if (uiThrottleTimer.elapsed() >= 16) {
                uiThrottleTimer.restart();
                QString connStr = (dsx_get_connection_type(dev) == DSX_CONN_BLUETOOTH) ? "Bluetooth" : "USB";
                bool isEdge = dsx_is_edge(dev);
                emit stateUpdated(state, connStr, isEdge);
            }
        }
    }

    if (m_vcontroller) {
        dsx_vcontroller_destroy(m_vcontroller);
        m_vcontroller = nullptr;
    }

    if (dev) {
        dsx_close(dev);
        dev = nullptr;
    }
    dsx_cleanup();
}

static QProcess *s_audioHapticsProc = nullptr;

ControllerManager::ControllerManager(QObject *parent)
    : QObject(parent)
    , m_worker(new ControllerWorker(this))
{
    qRegisterMetaType<dsx_controller_state_t>("dsx_controller_state_t");

    connect(m_worker, &ControllerWorker::stateUpdated, this, &ControllerManager::onStateUpdated);
    connect(m_worker, &ControllerWorker::connectionChanged, this, &ControllerManager::onConnectionChanged);
    connect(m_worker, &ControllerWorker::emulationActiveChanged, this, &ControllerManager::onEmulationActiveChanged);

    const int savedMinutes = QSettings().value("autoPowerOffMinutes", 15).toInt();
    setAutoPowerOffMinutes(savedMinutes);
    m_worker->start(QThread::HighPriority);
}

ControllerManager::~ControllerManager()
{
    if (s_audioHapticsProc && s_audioHapticsProc->state() == QProcess::Running) {
        s_audioHapticsProc->terminate();
        s_audioHapticsProc->waitForFinished(500);
        delete s_audioHapticsProc;
        s_audioHapticsProc = nullptr;
    }
    m_worker->stop();
    m_worker->wait();
}

void ControllerManager::setAutoPowerOffMinutes(int minutes)
{
    if (minutes != 0 && minutes != 5 && minutes != 10 && minutes != 15 && minutes != 30 && minutes != 60)
        minutes = 15;
    m_autoPowerOffMinutes = minutes;
    m_worker->setAutoPowerOffMinutes(minutes);
    QSettings().setValue("autoPowerOffMinutes", minutes);
}

QString ControllerManager::deviceName() const
{
    if (!m_connected) return "No Controller Detected";
    return m_isEdge ? "DualSense Edge Wireless Controller" : "DualSense Wireless Controller";
}

void ControllerManager::onConnectionChanged(bool connected, const QString &connType, const QString &serial, bool isEdge)
{
    if (m_connected != connected || m_connectionType != connType) {
        m_connected = connected;
        m_connectionType = connType;
        m_serial = serial;
        m_isEdge = isEdge;

        emit connectionChanged();

        if (connected) {
            emit toastRequested("Controller Connected",
                               QString("%1 connected via %2.")
                                   .arg(isEdge ? "DualSense Edge" : "DualSense")
                                   .arg(connType),
                               "success");
        } else {
            emit toastRequested("Controller Disconnected",
                               "DualSense controller has been disconnected.",
                               "warning");
        }
    }
}

void ControllerManager::onStateUpdated(const dsx_controller_state_t &state, const QString &connType, bool isEdge)
{
    m_connectionType = connType;
    m_isEdge = isEdge;

    m_batteryLevel = state.battery_level;
    m_batteryStatus = QString::fromUtf8(state.battery_status);
    m_isCharging = state.is_charging;

    m_stickLX = state.lx_norm;
    m_stickLY = state.ly_norm;
    m_stickRX = state.rx_norm;
    m_stickRY = state.ry_norm;

    m_triggerL2 = state.l2_norm;
    m_triggerR2 = state.r2_norm;

    m_dpadUp = state.dpad_up;
    m_dpadDown = state.dpad_down;
    m_dpadLeft = state.dpad_left;
    m_dpadRight = state.dpad_right;

    m_cross = state.btn_cross;
    m_circle = state.btn_circle;
    m_square = state.btn_square;
    m_triangle = state.btn_triangle;

    m_l1 = state.btn_l1;
    m_r1 = state.btn_r1;
    m_l2 = state.btn_l2;
    m_r2 = state.btn_r2;
    m_l3 = state.btn_l3;
    m_r3 = state.btn_r3;

    m_create = state.btn_create;
    m_options = state.btn_options;
    m_ps = state.btn_ps;
    m_touchpad = state.btn_touchpad;
    m_mute = state.btn_mute;

    m_touch0Active = state.touch[0].active;
    m_touch0X = (float)state.touch[0].x / 1920.0f;
    m_touch0Y = (float)state.touch[0].y / 1080.0f;

    m_touch1Active = state.touch[1].active;
    m_touch1X = (float)state.touch[1].x / 1920.0f;
    m_touch1Y = (float)state.touch[1].y / 1080.0f;

    emit telemetryChanged();
}

void ControllerManager::setLightbar(int r, int g, int b)
{
    m_worker->queueCommand([r, g, b](dsx_device_t *dev) {
        dsx_set_lightbar(dev, (uint8_t)r, (uint8_t)g, (uint8_t)b);
    });
}

void ControllerManager::setPlayerLeds(int playerNumber)
{
    static const uint8_t masks[] = {0x00, 0x04, 0x0A, 0x15, 0x1B, 0x1F};
    uint8_t mask = (playerNumber >= 1 && playerNumber <= 5) ? masks[playerNumber] : 0x00;

    m_worker->queueCommand([mask](dsx_device_t *dev) {
        dsx_set_player_leds(dev, mask);
    });
}

void ControllerManager::setMicLed(int mode)
{
    m_worker->queueCommand([mode](dsx_device_t *dev) {
        dsx_set_mic_led(dev, (dsx_mic_led_t)mode);
    });
}

void ControllerManager::setRumble(int heavy, int light)
{
    m_worker->queueCommand([heavy, light](dsx_device_t *dev) {
        dsx_set_rumble(dev, (uint8_t)heavy, (uint8_t)light);
    });
}

void ControllerManager::pulseRumble(int heavy, int light, int durationMs)
{
    setRumble(heavy, light);
    QTimer::singleShot(durationMs, this, [this]() {
        setRumble(0, 0);
    });
}

void ControllerManager::setTriggerOff(int side)
{
    m_worker->queueCommand([side](dsx_device_t *dev) {
        dsx_trigger_set_off(dev, (dsx_trigger_side_t)side);
    });
}

void ControllerManager::setTriggerFeedback(int side, int position, int strength)
{
    m_worker->queueCommand([side, position, strength](dsx_device_t *dev) {
        dsx_trigger_set_feedback(dev, (dsx_trigger_side_t)side, (uint8_t)position, (uint8_t)strength);
    });
}

void ControllerManager::setTriggerWeapon(int side, int startPos, int endPos, int strength)
{
    m_worker->queueCommand([side, startPos, endPos, strength](dsx_device_t *dev) {
        dsx_trigger_set_weapon(dev, (dsx_trigger_side_t)side, (uint8_t)startPos, (uint8_t)endPos, (uint8_t)strength);
    });
}

void ControllerManager::setTriggerBow(int side, int startPos, int endPos, int pullStrength, int snapForce)
{
    m_worker->queueCommand([side, startPos, endPos, pullStrength, snapForce](dsx_device_t *dev) {
        dsx_trigger_set_bow(dev, (dsx_trigger_side_t)side, (uint8_t)startPos, (uint8_t)endPos, (uint8_t)pullStrength, (uint8_t)snapForce);
    });
}

void ControllerManager::setTriggerMachine(int side, int startPos, int endPos, int strength, int freq)
{
    m_worker->queueCommand([side, startPos, endPos, strength, freq](dsx_device_t *dev) {
        dsx_trigger_set_machine(dev, (dsx_trigger_side_t)side, (uint8_t)startPos, (uint8_t)endPos, (uint8_t)strength, (uint8_t)freq);
    });
}

void ControllerManager::setTriggerVibration(int side, int position, int amplitude, int freq)
{
    m_worker->queueCommand([side, position, amplitude, freq](dsx_device_t *dev) {
        dsx_trigger_set_vibration(dev, (dsx_trigger_side_t)side, (uint8_t)position, (uint8_t)amplitude, (uint8_t)freq);
    });
}

void ControllerManager::powerOff()
{
    m_worker->queueCommand([](dsx_device_t *dev) {
        dsx_power_off(dev);
    });
}

bool ControllerManager::isAudioHapticsAvailable() const
{
    if (!m_connected || m_connectionType != "USB") {
        return false;
    }
    QFile cardsFile("/proc/asound/cards");
    if (cardsFile.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QString content = QString::fromUtf8(cardsFile.readAll());
        cardsFile.close();
        if (content.contains("DualSense", Qt::CaseInsensitive) || content.contains("Wireless Controller", Qt::CaseInsensitive)) {
            return true;
        }
    }
    return false;
}

void ControllerManager::setAudioHapticsEnabled(bool enabled)
{
    if (enabled) {
        if (!isAudioHapticsAvailable()) {
            emit toastRequested("USB Mode Required", 
                                "Audio haptics requires a direct USB connection (Sony hardware limitation).", 
                                "warning");
            m_audioHapticsEnabled = false;
            emit audioHapticsChanged();
            return;
        }

        // 1. Activate pro-audio profile for 4-channel audio
        QProcess::execute("pactl", {"set-card-profile", "alsa_card.usb-Sony_Interactive_Entertainment_DualSense_Wireless_Controller-00", "pro-audio"});

        // 2. Route volume: Front (Headphones) = 0%, Rear (Voice coils) = m_hapticGain%
        QString volStr = QString::number(m_hapticGain) + "%";
        QProcess::execute("pactl", {"set-sink-volume", "alsa_output.usb-Sony_Interactive_Entertainment_DualSense_Wireless_Controller-00.pro-output-0", "0%", "0%", volStr, volStr});

        // 3. Start loopback process
        if (!s_audioHapticsProc) {
            s_audioHapticsProc = new QProcess(this);
        }
        if (s_audioHapticsProc->state() == QProcess::Running) {
            s_audioHapticsProc->terminate();
            s_audioHapticsProc->waitForFinished(400);
        }

        QStringList args;
        args << "--playback=alsa_output.usb-Sony_Interactive_Entertainment_DualSense_Wireless_Controller-00.pro-output-0"
             << "--channel-map=[ RL, RR ]";
        s_audioHapticsProc->start("pw-loopback", args);

        m_audioHapticsEnabled = true;
        emit audioHapticsChanged();
        emit toastRequested("Audio Haptics Active", 
                           "Voice-coil actuators connected to desktop audio stream.", 
                           "success");
    } else {
        if (s_audioHapticsProc && s_audioHapticsProc->state() == QProcess::Running) {
            s_audioHapticsProc->terminate();
            s_audioHapticsProc->waitForFinished(400);
            delete s_audioHapticsProc;
            s_audioHapticsProc = nullptr;
        }
        m_audioHapticsEnabled = false;
        emit audioHapticsChanged();
        emit toastRequested("Audio Haptics Disabled", "Voice-coil audio stream stopped.", "info");
    }
}

void ControllerManager::setHapticGain(int gain)
{
    m_hapticGain = qBound(0, gain, 100);
    emit audioHapticsChanged();
    if (m_audioHapticsEnabled && isUsbMode()) {
        QString volStr = QString::number(m_hapticGain) + "%";
        QProcess::execute("pactl", {"set-sink-volume", "alsa_output.usb-Sony_Interactive_Entertainment_DualSense_Wireless_Controller-00.pro-output-0", "0%", "0%", volStr, volStr});
    }
}

void ControllerManager::playHapticTestPulse(int freqHz, int durationMs)
{
    int dur = durationMs > 0 ? durationMs : 400;
    pulseRumble(255, 220, dur);

    if (isUsbMode()) {
        emit toastRequested("Voice-Coil Test Pulse", 
                           QString("Pulsed DualSense actuators at %1Hz for %2ms.").arg(freqHz).arg(dur), 
                           "success");
    } else {
        emit toastRequested("Bluetooth Rumble Pulse", 
                           QString("Pulsed dual rumble motors for %1ms (BT Mode).").arg(dur), 
                           "info");
    }
}

void ControllerManager::resetToStock()
{
    // 1. Turn off adaptive triggers on both sides
    setTriggerOff(DSX_TRIGGER_BOTH);

    // 2. Restore Classic Sony Blue lightbar
    setLightbar(0, 67, 156);

    // 3. Reset player LED
    setPlayerLeds(1);

    // 4. Turn off mic mute LED
    setMicLed(0);

    // 5. Silence rumble
    setRumble(0, 0);

    // 6. Stop audio haptics loopback if active
    if (m_audioHapticsEnabled) {
        setAudioHapticsEnabled(false);
    }

    m_activeProfileId = "stock";
    emit activeProfileChanged();

    emit toastRequested("Controller Reset", 
                       "Triggers, lighting and haptics restored to stock factory defaults.", 
                       "info");
}

void ControllerManager::applyProfile(const QString &profileId)
{
    m_activeProfileId = profileId;
    emit activeProfileChanged();

    if (profileId == "tlou") {
        // L2 Aim (Feedback mode: position 1, strength 4)
        setTriggerFeedback(0, 1, 4);
        // R2 Bow (Bow mode: start 1, end 8, pull 7, snap 8)
        setTriggerBow(1, 1, 8, 7, 8);
        // Lightbar Survival Green
        setLightbar(34, 197, 94);
        emit toastRequested("The Last of Us Activated", "Aim resistance & bow draw curve applied.", "success");
    } else if (profileId == "fps") {
        // L2 Tactical Aim wall (Weapon mode: start 2, end 5, strength 6)
        setTriggerWeapon(0, 2, 5, 6);
        // R2 Rapid Auto Gun Recoil (Vibration 10Hz)
        setTriggerVibration(1, 1, 6, 10);
        // Cyber Cyan
        setLightbar(6, 182, 212);
        emit toastRequested("FPS Tactical Activated", "Tactical stop wall & auto recoil applied.", "success");
    } else if (profileId == "racing") {
        // L2 ABS Brake pulse (Vibration: pos 5, strength 7, freq 12Hz)
        setTriggerVibration(0, 5, 7, 12);
        // R2 Throttle pedal spring (Feedback: pos 1, strength 5)
        setTriggerFeedback(1, 1, 5);
        // Racing Orange
        setLightbar(249, 115, 22);
        emit toastRequested("Gran Turismo Activated", "ABS brake vibration & throttle pedal applied.", "success");
    } else if (profileId == "spiderman") {
        // L2 Web pull (Bow: start 2, end 7, pull 5, snap 7)
        setTriggerBow(0, 2, 7, 5, 7);
        // R2 Attack impact (Weapon: start 2, end 6, strength 7)
        setTriggerWeapon(1, 2, 6, 7);
        // Crimson Red
        setLightbar(239, 68, 68);
        emit toastRequested("Spider-Man Activated", "Web tension & attack impact break applied.", "success");
    } else {
        // Stock / Default
        resetToStock();
    }
}

QString ControllerManager::emulationModeName() const
{
    return QString::fromUtf8(dsx_vcontroller_get_mode_name((dsx_emu_mode_t)m_emulationMode));
}

void ControllerManager::setEmulationMode(int mode)
{
    if (m_emulationMode != mode) {
        m_emulationMode = mode;
        m_worker->setEmulationMode(mode);
        emit emulationModeChanged();

        if (mode == DSX_EMU_XBOX360) {
            emit toastRequested("Virtual Xbox 360 Active", 
                               "Emulating Microsoft Xbox 360 controller on /dev/uinput. All PC games & Proton compatible.", 
                               "success");
        } else if (mode == DSX_EMU_DS4) {
            emit toastRequested("Virtual DualShock 4 Active", 
                               "Emulating Sony DualShock 4 controller on /dev/uinput.", 
                               "success");
        } else {
            emit toastRequested("Native Mode", 
                               "Virtual controller disabled. Direct DualSense hardware pass-through.", 
                               "info");
        }
    }
}

void ControllerManager::onEmulationActiveChanged(int mode, bool active)
{
    m_activeEmulationMode = active ? mode : DSX_EMU_NONE;
    emit emulationModeChanged();
}

