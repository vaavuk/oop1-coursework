#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext> // Обязательно для rootContext()
#include <QQuickStyle>
#include "GameWorld.h"

int main(int argc, char *argv[]) {
    // 1. Устанавливаем стиль ПЕРЕД созданием app
    QQuickStyle::setStyle("Basic");

    // 2. Создаем app
    QGuiApplication app(argc, argv);

    QQmlApplicationEngine engine;

    // 3. Создаем единственный экземпляр игрового мира
    GameWorld gameWorld;

    // 4. Передаем его в QML-контекст под именем "gameWorld"
    engine.rootContext()->setContextProperty("gameWorld", &gameWorld);

    QObject::connect(&engine, &QQmlApplicationEngine::objectCreationFailed,
                     &app, []() { QCoreApplication::exit(-1); },
                     Qt::QueuedConnection);

    engine.loadFromModule("Disabled_wheel", "Main");

    return app.exec();
}