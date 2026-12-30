#pragma once
#include <QObject>
#include <box2d/box2d.h>

// Состояния зомби для логики и анимации
enum class ZombieState {
    Idle,
    Walk,
    Crawling,
    Death
};
Q_DECLARE_METATYPE(ZombieState)

class Zombie : public QObject {
    Q_OBJECT
    Q_PROPERTY(float x READ x NOTIFY positionChanged)
    Q_PROPERTY(float y READ y NOTIFY positionChanged)
    Q_PROPERTY(float angle READ angle NOTIFY positionChanged)
    Q_PROPERTY(bool isChasing READ isChasing NOTIFY stateChanged)
    Q_PROPERTY(ZombieState state READ currentState NOTIFY stateChanged)
    Q_ENUMS(ZombieState)

public:
    explicit Zombie(float startX, float startY, b2World *world = nullptr, QObject *parent = nullptr);
    ~Zombie();

    void update(float dt, float targetX, float targetY, b2World *world = nullptr);

    // Система получения урона
    Q_INVOKABLE void takeDamage(float amount);

    // Геттеры
    float x() const { return m_x; }
    float y() const { return m_y; }
    float angle() const { return m_angle * (180.0f / M_PI); }
    bool isChasing() const { return m_isChasing; }
    ZombieState currentState() const { return m_state; }
    bool isDead() const { return m_state == ZombieState::Death; }

    // Таймеры и переменные блуждания
    float m_lostSightTimer = 0.0f;
    float m_wanderTimer = 0.0f;
    bool m_isWanderPausing = false;
    float m_wanderAngle = 0.0f;

signals:
    void positionChanged();
    void stateChanged();

private:
    bool checkRay(b2World *world, const b2Vec2 &start, const b2Vec2 &end);
    bool checkLineOfSight(b2World *world, float targetX, float targetY);

    float m_x;
    float m_y;
    float m_width;
    float m_height;
    float m_angle;
    float m_speed;

    bool m_isChasing = false;          // Флаг: увидел ли зомби игрока
    float m_visionDistance = 450.0f;   // Радиус зрения зомби в пикселях (~14 метров)

    // Характеристики здоровья и текущего состояния
    ZombieState m_state = ZombieState::Idle;
    float m_health = 100.0f;

    b2Body *m_body = nullptr;          // Собственный физический коллайдер в Box2D
};