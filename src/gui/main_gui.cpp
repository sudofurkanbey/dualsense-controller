#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>
#include <QIcon>
#include <QQuickStyle>

#include "controller_manager.h"

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);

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

    return app.exec();
}
