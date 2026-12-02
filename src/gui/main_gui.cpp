#include <QApplication>
#include <QWindow>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QIcon>
#include <QQuickStyle>

#include "controller_manager.h"
#include "tray_controller.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    app.setApplicationName("dualsense-controller");
    app.setApplicationDisplayName("DualSense Controller");
    app.setOrganizationName("DualSenseController");
    app.setOrganizationDomain("dualsense-controller.local");

    QQuickStyle::setStyle("Basic");

    QQmlApplicationEngine engine;

    auto *controllerManager = new ControllerManager(&app);
    engine.rootContext()->setContextProperty("controller", controllerManager);

    const QUrl url(QStringLiteral("qrc:/Main.qml"));
    QObject::connect(&engine, &QQmlApplicationEngine::objectCreated,
                     &app, [url](QObject *obj, const QUrl &objUrl) {
        if (!obj && url == objUrl)
            QCoreApplication::exit(-1);
    }, Qt::QueuedConnection);

    engine.load(url);
    if (engine.rootObjects().isEmpty())
        return -1;
    auto *window = qobject_cast<QWindow *>(engine.rootObjects().first());
    if (!window)
        return -1;
    auto *tray = new TrayController(controllerManager, window, &app);
    engine.rootContext()->setContextProperty("trayController", tray);

    return app.exec();
}
