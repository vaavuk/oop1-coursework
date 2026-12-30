#pragma once
#include <QObject>
#include <QTimer>
#include <QQmlEngine>
#include <QRandomGenerator>
#include <QList>
#include <box2d/box2d.h>
#include <cmath>
#include "zombie.h"

class GameWorld : public QObject {
    Q_OBJECT
    QML_ELEMENT

    Q_PROPERTY(float playerX READ playerX NOTIFY playerMoved)
    Q_PROPERTY(float playerY READ playerY NOTIFY playerMoved)
    Q_PROPERTY(float playerAngle READ playerAngle NOTIFY playerMoved)
    Q_PROPERTY(QQmlListProperty<Zombie> zombies READ zombies NOTIFY zombiesChanged)

public:
    explicit GameWorld(QObject *parent = nullptr) : QObject(parent), world(b2Vec2(0.0f, 0.0f)) {
        // 1. Создаем тело игрока (коляски)
        b2BodyDef bodyDef;
        bodyDef.type = b2_dynamicBody;
        bodyDef.position.Set(40.0f, 40.0f);
        bodyDef.linearDamping = 2.0f;
        bodyDef.angularDamping = 3.0f;
        bodyDef.bullet = true;
        playerBody = world.CreateBody(&bodyDef);

        b2PolygonShape box;
        box.SetAsBox(1.0f, 0.8f);

        b2FixtureDef fixtureDef;
        fixtureDef.shape = &box;
        fixtureDef.density = 1.0f;
        fixtureDef.friction = 0.4f;
        fixtureDef.restitution = 0.1f;
        playerBody->CreateFixture(&fixtureDef);

        // 2. Создаем физические границы уровня (3000x3000 пикселей)
        createBoxCollider(0, 0, 3000, 20, true);       // Верхняя стена
        createBoxCollider(0, 2980, 3000, 20, true);   // Нижняя стена
        createBoxCollider(0, 0, 20, 3000, true);       // Левая стена
        createBoxCollider(2980, 0, 20, 3000, true);   // Правая стена

        // 3. Запуск игрового цикла 60 FPS
        connect(&timer, &QTimer::timeout, this, &GameWorld::updatePhysics);
        timer.start(16);
    }

    ~GameWorld() {
        qDeleteAll(m_zombies);
        m_zombies.clear();
    }

    float playerX() const { return playerBody ? playerBody->GetPosition().x * 32.0f : 0.0f; }
    float playerY() const { return playerBody ? playerBody->GetPosition().y * 32.0f : 0.0f; }
    float playerAngle() const { return playerBody ? playerBody->GetAngle() * (180.0f / M_PI) : 0.0f; }

    QQmlListProperty<Zombie> zombies() {
        return QQmlListProperty<Zombie>(this, &m_zombies,
                                        [](QQmlListProperty<Zombie> *list, Zombie *zombie) {
                                            reinterpret_cast<QList<Zombie*>*>(list->data)->append(zombie);
                                        },
                                        [](QQmlListProperty<Zombie> *list) -> qsizetype {
                                            return reinterpret_cast<QList<Zombie*>*>(list->data)->count();
                                        },
                                        [](QQmlListProperty<Zombie> *list, qsizetype index) -> Zombie* {
                                            return reinterpret_cast<QList<Zombie*>*>(list->data)->at(index);
                                        },
                                        [](QQmlListProperty<Zombie> *list) {
                                            reinterpret_cast<QList<Zombie*>*>(list->data)->clear();
                                        }
                                        );
    }

    Q_INVOKABLE void createBoxCollider(float x, float y, float width, float height, bool isStatic = true) {
        b2BodyDef bodyDef;
        bodyDef.type = isStatic ? b2_staticBody : b2_dynamicBody;

        float centerX = (x + width / 2.0f) / 32.0f;
        float centerY = (y + height / 2.0f) / 32.0f;
        bodyDef.position.Set(centerX, centerY);

        b2Body* body = world.CreateBody(&bodyDef);

        b2PolygonShape box;
        box.SetAsBox((width / 32.0f) / 2.0f, (height / 32.0f) / 2.0f);

        b2FixtureDef fixtureDef;
        fixtureDef.shape = &box;
        fixtureDef.density = isStatic ? 0.0f : 1.0f;
        fixtureDef.friction = 0.5f;
        fixtureDef.restitution = 0.2f;

        body->CreateFixture(&fixtureDef);
    }

    Q_INVOKABLE void applyWheelImpulse(float left, float right) {
        if (!playerBody) return;

        playerBody->SetAwake(true);

        float impulseMagnitude = (left + right) * 10.0f;
        float angularImpulse = (left - right) * 5.0f;

        float angle = playerBody->GetAngle();
        b2Vec2 impulseVec(impulseMagnitude * cos(angle), impulseMagnitude * sin(angle));

        playerBody->ApplyLinearImpulseToCenter(impulseVec, true);
        playerBody->ApplyAngularImpulse(angularImpulse, true);
    }

signals:
    void playerMoved();
    void zombiesChanged();

private:
    void updatePhysics() {
        float dt = 1.0f / 60.0f;

        // Шаг физики Box2D
        world.Step(dt, 6, 2);

        // Спавн зомби (раз в ~0.75 секунды)
        m_zombieSpawnTimer += dt;
        if (m_zombieSpawnTimer >= 0.75f) {
            m_zombieSpawnTimer = 0.0f;
            spawnZombieAroundPlayer();
        }

        // Обновление позиций всех зомби с передачей мира для рейкастов
        float pX = playerX();
        float pY = playerY();
        for (Zombie* zombie : m_zombies) {
            zombie->update(dt, pX, pY, &world);
        }

        emit playerMoved();
        emit zombiesChanged();
    }

    void spawnZombieAroundPlayer() {
        // Ограничение лимита зомби на карте
        if (m_zombies.size() >= 15) return;

        float pX = playerX();
        float pY = playerY();

        int side = QRandomGenerator::global()->bounded(4);
        float screenW = 1280.0f;
        float screenH = 720.0f;

        float spawnX = pX;
        float spawnY = pY;

        switch (side) {
        case 0: // Слева
            spawnX = pX - (screenW / 2) - 100;
            spawnY = pY + QRandomGenerator::global()->bounded(static_cast<int>(screenH)) - (screenH / 2);
            break;
        case 1: // Справа
            spawnX = pX + (screenW / 2) + 100;
            spawnY = pY + QRandomGenerator::global()->bounded(static_cast<int>(screenH)) - (screenH / 2);
            break;
        case 2: // Сверху
            spawnX = pX + QRandomGenerator::global()->bounded(static_cast<int>(screenW)) - (screenW / 2);
            spawnY = pY - (screenH / 2) - 100;
            break;
        case 3: // Снизу
            spawnX = pX + QRandomGenerator::global()->bounded(static_cast<int>(screenW)) - (screenW / 2);
            spawnY = pY + (screenH / 2) + 100;
            break;
        }

        spawnX = std::clamp(spawnX, 50.0f, 2950.0f);
        spawnY = std::clamp(spawnY, 50.0f, 2950.0f);

        Zombie* newZombie = new Zombie(spawnX, spawnY, &world, this);
        m_zombies.append(newZombie);
    }

    b2World world;
    b2Body* playerBody = nullptr;
    QTimer timer;

    QList<Zombie*> m_zombies;
    float m_zombieSpawnTimer = 0.0f;
};