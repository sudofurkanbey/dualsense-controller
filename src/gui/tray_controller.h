#ifndef TRAY_CONTROLLER_H
#define TRAY_CONTROLLER_H

#include <QObject>
#include <QSystemTrayIcon>

class QAction;
class ControllerManager;
class QMenu;
class QWindow;

class TrayController : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QString language READ language WRITE setLanguage NOTIFY languageChanged)
public:
    TrayController(ControllerManager *controller, QWindow *window, QObject *parent = nullptr);
    ~TrayController() override;
    QString language() const { return m_language; }
    void setLanguage(const QString &language);

signals:
    void languageChanged();

protected:
    bool eventFilter(QObject *watched, QEvent *event) override;

private:
    void updateMenu();
    void showWindow();
    ControllerManager *m_controller;
    QWindow *m_window;
    QSystemTrayIcon m_tray;
    QMenu *m_menu;
    QMenu *m_autoPowerOffMenu;
    QAction *m_showAction;
    QAction *m_batteryAction;
    QAction *m_emulationAction;
    QAction *m_resetAction;
    QAction *m_quitAction;
    QString m_language{"en"};
    bool m_quitting{false};
    bool m_lowBatteryNotified{false};
};

#endif
