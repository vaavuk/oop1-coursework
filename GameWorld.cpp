#include "GameWorld.h"

GameWorld::GameWorld(QObject *parent) : QObject(parent), m_world(b2Vec2(0.0f, 0.0f)) {
    m_player = new Player(&m_world, this);

    // Пример создания карты мира
    addStaticObject(400, 300, 100, 100, "wall");
    addStaticObject(200, 500, 200, 50, "wall");
    addStaticObject(600, 150, 64, 64, "tree");
}

void GameWorld::addStaticObject(float x, float y, float width, float height, const QString &type) {
    // 1. Создаем физическое тело в Box2D
    b2BodyDef bodyDef;
    bodyDef.position.Set(x / 30.0f, y / 30.0f);
    b2Body* body = m_world.CreateBody(&bodyDef);

    b2PolygonShape box;
    box.SetAsBox((width / 2.0f) / 30.0f, (height / 2.0f) / 30.0f);
    body->CreateFixture(&box, 0.0f);

    // 2. Сохраняем метаданные для QML
    QVariantMap obj;
    obj["x"] = x;
    obj["y"] = y;
    obj["width"] = width;
    obj["height"] = height;
    obj["type"] = type;

    m_staticObjects.append(obj);
    emit staticObjectsChanged();
}