#include "tray_controller.h"
#include "controller_manager.h"

#include <QAction>
#include <QActionGroup>
#include <QApplication>
#include <QCloseEvent>
#include <QEvent>
#include <QIcon>
#include <QMenu>
#include <QTimer>
#include <QWindow>

TrayController::TrayController(ControllerManager *controller, QWindow *window, QObject *parent)
    : QObject(parent), m_controller(controller), m_window(window), m_tray(this),
      m_menu(new QMenu), m_autoPowerOffMenu(nullptr), m_showAction(m_menu->addAction(QString())),
      m_batteryAction(m_menu->addAction(QString())),
      m_emulationAction(m_menu->addAction(QString())),
      m_resetAction(nullptr), m_quitAction(nullptr)
{
    m_batteryAction->setEnabled(false);
    m_emulationAction->setEnabled(false);
    m_menu->addSeparator();
    m_autoPowerOffMenu = m_menu->addMenu(QString());
    auto *timeoutGroup = new QActionGroup(m_autoPowerOffMenu);
    for (int minutes : {0, 5, 10, 15, 30, 60}) {
        auto *action = m_autoPowerOffMenu->addAction(QString());
        action->setCheckable(true);
        action->setData(minutes);
        action->setChecked(minutes == controller->autoPowerOffMinutes());
        timeoutGroup->addAction(action);
        connect(action, &QAction::triggered, this, [controller, minutes] {
            controller->setAutoPowerOffMinutes(minutes);
        });
    }
    m_resetAction = m_menu->addAction(QString());
    m_quitAction = m_menu->addAction(QString());
    m_tray.setIcon(QIcon(":/dualsense-controller.svg"));
    m_tray.setContextMenu(m_menu);
    connect(m_showAction, &QAction::triggered, this, &TrayController::showWindow);
    connect(m_resetAction, &QAction::triggered, controller, &ControllerManager::resetToStock);
    connect(m_quitAction, &QAction::triggered, this, [this] {
        m_quitting = true;
        qApp->quit();
    });
    connect(&m_tray, &QSystemTrayIcon::activated, this, [this](QSystemTrayIcon::ActivationReason reason) {
        if (reason == QSystemTrayIcon::Trigger || reason == QSystemTrayIcon::DoubleClick)
            showWindow();
    });
    connect(controller, &ControllerManager::connectionChanged, this, &TrayController::updateMenu);
    connect(controller, &ControllerManager::telemetryChanged, this, &TrayController::updateMenu);
    connect(controller, &ControllerManager::telemetryChanged, this, [this] {
        const bool tr = m_language == "tr";
    if (m_controller->isConnected() && m_controller->batteryStatus() == "Discharging") {
        if (m_controller->batteryLevel() < 15 && !m_lowBatteryNotified && m_tray.isVisible()
            && QSystemTrayIcon::supportsMessages()) {
            m_tray.showMessage(tr ? "Düşük pil" : "Low battery",
                tr ? QString("Kolun pili %%1 seviyesinde.").arg(m_controller->batteryLevel())
                   : QString("Controller battery is at %1%.").arg(m_controller->batteryLevel()),
                QSystemTrayIcon::Warning);
            m_lowBatteryNotified = true;
        } else if (m_controller->batteryLevel() >= 15) {
            m_lowBatteryNotified = false;
        }
    } else if (m_controller->isConnected() && m_controller->isCharging()) {
        m_lowBatteryNotified = false;
    }
    });
    connect(controller, &ControllerManager::emulationModeChanged, this, &TrayController::updateMenu);
    window->installEventFilter(this);
    updateMenu();
    if (QSystemTrayIcon::isSystemTrayAvailable()) {
        qApp->setQuitOnLastWindowClosed(false);
        m_tray.show();
    }
}

TrayController::~TrayController()
{
    m_tray.setContextMenu(nullptr);
    delete m_menu;
}

void TrayController::setLanguage(const QString &language)
{
    if (m_language == language) return;
    m_language = language;
    updateMenu();
    emit languageChanged();
}

void TrayController::updateMenu()
{
    const bool tr = m_language == "tr";
    m_autoPowerOffMenu->setTitle(tr ? "Bluetooth otomatik kapatma" : "Bluetooth auto power-off");
    for (QAction *action : m_autoPowerOffMenu->actions()) {
        const int minutes = action->data().toInt();
        action->setText(minutes == 0 ? (tr ? "Kapalı" : "Off")
                                    : QString(tr ? "%1 dakika" : "%1 minutes").arg(minutes));
    }
    m_showAction->setText(tr ? "Pencereyi Göster" : "Show Window");
    m_resetAction->setText(tr ? "Stock Hale Dön" : "Reset to Stock");
    m_resetAction->setEnabled(m_controller->isConnected());
    m_quitAction->setText(tr ? "Çıkış" : "Quit");
    QString battery = m_controller->isConnected()
        ? QString("%1% (%2)").arg(m_controller->batteryLevel()).arg(m_controller->batteryStatus())
        : (tr ? "Bağlı değil" : "Disconnected");
    QString emulation = m_controller->activeEmulationMode() == DSX_EMU_NONE
        ? (tr ? "Kapalı" : "Off")
        : QString::fromUtf8(dsx_vcontroller_get_mode_name(static_cast<dsx_emu_mode_t>(m_controller->activeEmulationMode())));
    m_batteryAction->setText((tr ? "Pil: " : "Battery: ") + battery);
    m_emulationAction->setText((tr ? "Emülasyon: " : "Emulation: ") + emulation);
    m_tray.setToolTip(QString("DualSense Controller\n%1\n%2").arg(m_batteryAction->text(), m_emulationAction->text()));
}

void TrayController::showWindow()
{
    m_window->showNormal();
    m_window->raise();
    m_window->requestActivate();
}

bool TrayController::eventFilter(QObject *watched, QEvent *event)
{
    if (watched == m_window && !m_quitting && m_tray.isVisible() && QSystemTrayIcon::isSystemTrayAvailable()) {
        if (event->type() == QEvent::Close) {
            static_cast<QCloseEvent *>(event)->ignore();
            m_window->hide();
            return true;
        }
        if (event->type() == QEvent::WindowStateChange && (m_window->windowState() & Qt::WindowMinimized)) {
            QTimer::singleShot(0, this, [this] {
                if (m_tray.isVisible() && QSystemTrayIcon::isSystemTrayAvailable()
                    && (m_window->windowState() & Qt::WindowMinimized))
                    m_window->hide();
            });
        }
    }
    return QObject::eventFilter(watched, event);
}
