#ifndef CONTROLLER_MANAGER_H
#define CONTROLLER_MANAGER_H

#include <QObject>
#include <QThread>
#include <QMutex>
#include <QColor>
#include <atomic>

extern "C" {
#include "dsx/dualsense.h"
#include "dsx/virtual_controller.h"
}

class ControllerWorker : public QThread
{
    Q_OBJECT
public:
    explicit ControllerWorker(QObject *parent = nullptr);
    ~ControllerWorker() override;

    void stop();
    void queueCommand(std::function<void(dsx_device_t*)> cmd);
    void setEmulationMode(int mode);
    void setAutoPowerOffMinutes(int minutes);

signals:
    void stateUpdated(const dsx_controller_state_t &state, const QString &connType, bool isEdge);
    void connectionChanged(bool connected, const QString &connType, const QString &serial, bool isEdge);
    void emulationActiveChanged(int mode, bool active);

protected:
    void run() override;

private:
    std::atomic<bool> m_running{true};
    std::atomic<int> m_targetEmuMode{DSX_EMU_NONE};
    std::atomic<int> m_autoPowerOffMinutes{15};
    dsx_vcontroller_t *m_vcontroller{nullptr};
    QMutex m_cmdMutex;
    QList<std::function<void(dsx_device_t*)>> m_pendingCmds;
};

class ControllerManager : public QObject
{
    Q_OBJECT

    /* Connection Properties */
    Q_PROPERTY(bool connected READ isConnected NOTIFY connectionChanged)
    Q_PROPERTY(QString deviceName READ deviceName NOTIFY connectionChanged)
    Q_PROPERTY(QString connectionType READ connectionType NOTIFY connectionChanged)
    Q_PROPERTY(QString serialNumber READ serialNumber NOTIFY connectionChanged)
    Q_PROPERTY(bool isEdge READ isEdge NOTIFY connectionChanged)

    /* Connection & Hardware Mode */
    Q_PROPERTY(bool isUsbMode READ isUsbMode NOTIFY connectionChanged)
    Q_PROPERTY(bool isBluetoothMode READ isBluetoothMode NOTIFY connectionChanged)

    /* Virtual Controller Emulation (Xbox 360 / DualShock 4) */
    Q_PROPERTY(int emulationMode READ emulationMode WRITE setEmulationMode NOTIFY emulationModeChanged)
    Q_PROPERTY(QString emulationModeName READ emulationModeName NOTIFY emulationModeChanged)
    Q_PROPERTY(bool isEmulating READ isEmulating NOTIFY emulationModeChanged)

    /* Audio-to-Haptics (USB Exclusive) */
    Q_PROPERTY(bool audioHapticsAvailable READ isAudioHapticsAvailable NOTIFY audioHapticsChanged)
    Q_PROPERTY(bool audioHapticsEnabled READ isAudioHapticsEnabled NOTIFY audioHapticsChanged)
    Q_PROPERTY(int hapticGain READ hapticGain NOTIFY audioHapticsChanged)
    Q_PROPERTY(QString activeProfileId READ activeProfileId NOTIFY activeProfileChanged)

    /* Battery */
    Q_PROPERTY(int batteryLevel READ batteryLevel NOTIFY telemetryChanged)
    Q_PROPERTY(QString batteryStatus READ batteryStatus NOTIFY telemetryChanged)
    Q_PROPERTY(bool isCharging READ isCharging NOTIFY telemetryChanged)

    /* Analog Sticks (-1.0 to 1.0) */
    Q_PROPERTY(float stickLX READ stickLX NOTIFY telemetryChanged)
    Q_PROPERTY(float stickLY READ stickLY NOTIFY telemetryChanged)
    Q_PROPERTY(float stickRX READ stickRX NOTIFY telemetryChanged)
    Q_PROPERTY(float stickRY READ stickRY NOTIFY telemetryChanged)

    /* Triggers (0.0 to 1.0) */
    Q_PROPERTY(float triggerL2 READ triggerL2 NOTIFY telemetryChanged)
    Q_PROPERTY(float triggerR2 READ triggerR2 NOTIFY telemetryChanged)

    /* Buttons */
    Q_PROPERTY(bool dpadUp READ dpadUp NOTIFY telemetryChanged)
    Q_PROPERTY(bool dpadDown READ dpadDown NOTIFY telemetryChanged)
    Q_PROPERTY(bool dpadLeft READ dpadLeft NOTIFY telemetryChanged)
    Q_PROPERTY(bool dpadRight READ dpadRight NOTIFY telemetryChanged)
    Q_PROPERTY(bool btnCross READ btnCross NOTIFY telemetryChanged)
    Q_PROPERTY(bool btnCircle READ btnCircle NOTIFY telemetryChanged)
    Q_PROPERTY(bool btnSquare READ btnSquare NOTIFY telemetryChanged)
    Q_PROPERTY(bool btnTriangle READ btnTriangle NOTIFY telemetryChanged)
    Q_PROPERTY(bool btnL1 READ btnL1 NOTIFY telemetryChanged)
    Q_PROPERTY(bool btnR1 READ btnR1 NOTIFY telemetryChanged)
    Q_PROPERTY(bool btnL2 READ btnL2 NOTIFY telemetryChanged)
    Q_PROPERTY(bool btnR2 READ btnR2 NOTIFY telemetryChanged)
    Q_PROPERTY(bool btnL3 READ btnL3 NOTIFY telemetryChanged)
    Q_PROPERTY(bool btnR3 READ btnR3 NOTIFY telemetryChanged)
    Q_PROPERTY(bool btnCreate READ btnCreate NOTIFY telemetryChanged)
    Q_PROPERTY(bool btnOptions READ btnOptions NOTIFY telemetryChanged)
    Q_PROPERTY(bool btnPs READ btnPs NOTIFY telemetryChanged)
    Q_PROPERTY(bool btnTouchpad READ btnTouchpad NOTIFY telemetryChanged)
    Q_PROPERTY(bool btnMute READ btnMute NOTIFY telemetryChanged)

    /* Touchpad & Sensors */
    Q_PROPERTY(bool touch0Active READ touch0Active NOTIFY telemetryChanged)
    Q_PROPERTY(float touch0X READ touch0X NOTIFY telemetryChanged)
    Q_PROPERTY(float touch0Y READ touch0Y NOTIFY telemetryChanged)
    Q_PROPERTY(bool touch1Active READ touch1Active NOTIFY telemetryChanged)
    Q_PROPERTY(float touch1X READ touch1X NOTIFY telemetryChanged)
    Q_PROPERTY(float touch1Y READ touch1Y NOTIFY telemetryChanged)

public:
    explicit ControllerManager(QObject *parent = nullptr);
    ~ControllerManager() override;

    bool isConnected() const { return m_connected; }
    QString deviceName() const;
    QString connectionType() const { return m_connectionType; }
    QString serialNumber() const { return m_serial; }
    bool isEdge() const { return m_isEdge; }
    bool isUsbMode() const { return m_connected && (m_connectionType == "USB"); }
    bool isBluetoothMode() const { return m_connected && (m_connectionType == "Bluetooth"); }

    bool isAudioHapticsAvailable() const;
    bool isAudioHapticsEnabled() const { return m_audioHapticsEnabled; }
    int hapticGain() const { return m_hapticGain; }
    QString activeProfileId() const { return m_activeProfileId; }

    int emulationMode() const { return m_emulationMode; }
    int activeEmulationMode() const { return m_activeEmulationMode; }
    int autoPowerOffMinutes() const { return m_autoPowerOffMinutes; }
    void setAutoPowerOffMinutes(int minutes);
    QString emulationModeName() const;
    bool isEmulating() const { return m_emulationMode != DSX_EMU_NONE; }

    int batteryLevel() const { return m_batteryLevel; }
    QString batteryStatus() const { return m_batteryStatus; }
    bool isCharging() const { return m_isCharging; }

    float stickLX() const { return m_stickLX; }
    float stickLY() const { return m_stickLY; }
    float stickRX() const { return m_stickRX; }
    float stickRY() const { return m_stickRY; }
    float triggerL2() const { return m_triggerL2; }
    float triggerR2() const { return m_triggerR2; }

    bool dpadUp() const { return m_dpadUp; }
    bool dpadDown() const { return m_dpadDown; }
    bool dpadLeft() const { return m_dpadLeft; }
    bool dpadRight() const { return m_dpadRight; }
    bool btnCross() const { return m_cross; }
    bool btnCircle() const { return m_circle; }
    bool btnSquare() const { return m_square; }
    bool btnTriangle() const { return m_triangle; }
    bool btnL1() const { return m_l1; }
    bool btnR1() const { return m_r1; }
    bool btnL2() const { return m_l2; }
    bool btnR2() const { return m_r2; }
    bool btnL3() const { return m_l3; }
    bool btnR3() const { return m_r3; }
    bool btnCreate() const { return m_create; }
    bool btnOptions() const { return m_options; }
    bool btnPs() const { return m_ps; }
    bool btnTouchpad() const { return m_touchpad; }
    bool btnMute() const { return m_mute; }

    bool touch0Active() const { return m_touch0Active; }
    float touch0X() const { return m_touch0X; }
    float touch0Y() const { return m_touch0Y; }
    bool touch1Active() const { return m_touch1Active; }
    float touch1X() const { return m_touch1X; }
    float touch1Y() const { return m_touch1Y; }

    /* QML Invokable Control Functions */
    Q_INVOKABLE void setLightbar(int r, int g, int b);
    Q_INVOKABLE void setPlayerLeds(int playerNumber);
    Q_INVOKABLE void setMicLed(int mode);
    Q_INVOKABLE void setRumble(int heavy, int light);
    Q_INVOKABLE void pulseRumble(int heavy = 255, int light = 255, int durationMs = 1000);

    /* Audio-to-Haptics (USB Only) */
    Q_INVOKABLE void setAudioHapticsEnabled(bool enabled);
    Q_INVOKABLE void setHapticGain(int gain);
    Q_INVOKABLE void playHapticTestPulse(int freqHz = 75, int durationMs = 400);

    /* Controller Presets & Stock Reset */
    Q_INVOKABLE void resetToStock();
    Q_INVOKABLE void applyProfile(const QString &profileId);

    /* Virtual Controller Emulation */
    Q_INVOKABLE void setEmulationMode(int mode);

    /* Adaptive Triggers */
    Q_INVOKABLE void setTriggerOff(int side);
    Q_INVOKABLE void setTriggerFeedback(int side, int position, int strength);
    Q_INVOKABLE void setTriggerWeapon(int side, int startPos, int endPos, int strength);
    Q_INVOKABLE void setTriggerBow(int side, int startPos, int endPos, int pullStrength, int snapForce);
    Q_INVOKABLE void setTriggerMachine(int side, int startPos, int endPos, int strength, int freq);
    Q_INVOKABLE void setTriggerVibration(int side, int position, int amplitude, int freq);

    /* Remote Power Off */
    Q_INVOKABLE void powerOff();

signals:
    void connectionChanged();
    void telemetryChanged();
    void audioHapticsChanged();
    void activeProfileChanged();
    void emulationModeChanged();
    void toastRequested(const QString &title, const QString &message, const QString &type);

private slots:
    void onStateUpdated(const dsx_controller_state_t &state, const QString &connType, bool isEdge);
    void onConnectionChanged(bool connected, const QString &connType, const QString &serial, bool isEdge);
    void onEmulationActiveChanged(int mode, bool active);

private:
    ControllerWorker *m_worker;

    bool m_connected{false};
    QString m_connectionType{"Disconnected"};
    QString m_serial{""};
    bool m_isEdge{false};

    int m_emulationMode{DSX_EMU_NONE};
    int m_activeEmulationMode{DSX_EMU_NONE};
    int m_autoPowerOffMinutes{15};

    bool m_audioHapticsEnabled{false};
    int m_hapticGain{80};
    QString m_activeProfileId{"stock"};

    int m_batteryLevel{0};
    QString m_batteryStatus{"Unknown"};
    bool m_isCharging{false};

    float m_stickLX{0}, m_stickLY{0}, m_stickRX{0}, m_stickRY{0};
    float m_triggerL2{0}, m_triggerR2{0};

    bool m_dpadUp{false}, m_dpadDown{false}, m_dpadLeft{false}, m_dpadRight{false};
    bool m_cross{false}, m_circle{false}, m_square{false}, m_triangle{false};
    bool m_l1{false}, m_r1{false}, m_l2{false}, m_r2{false}, m_l3{false}, m_r3{false};
    bool m_create{false}, m_options{false}, m_ps{false}, m_touchpad{false}, m_mute{false};

    bool m_touch0Active{false};
    float m_touch0X{0}, m_touch0Y{0};
    bool m_touch1Active{false};
    float m_touch1X{0}, m_touch1Y{0};
};

#endif // CONTROLLER_MANAGER_H
