#include <QGuiApplication>
#include <QQmlApplicationEngine>

#include <AnotherRipple.h>

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);

    AnotherRipple::init();

    QQmlApplicationEngine engine;
    const QUrl url(QStringLiteral("qrc:/main.qml"));
    QObject::connect(&engine, &QQmlApplicationEngine::objectCreationFailed,
                     &app, []() { QCoreApplication::exit(-1); }, Qt::QueuedConnection);
    engine.load(url);

    return app.exec();
}
