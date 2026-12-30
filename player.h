#pragma once
#include <QObject>
#include <box2d/box2d.h>

class Player : public QObject {
    Q_OBJECT
    // Эти свойства читает QML. Сигнал positionChanged заставляет картинку сдвинуться!
    Q_PROPERTY(float x READ x NOTIFY positionChanged)
    Q_PROPERTY(float y READ y NOTIFY positionChanged)
    Q_PROPERTY(float angle READ angle NOTIFY positionChanged)

public:
    explicit Player(b2World* world, QObject *parent = nullptr);

    float x() const { return m_x; }
    float y() const { return m_y; }
    float angle() const { return m_angle; }

    Q_INVOKABLE void applyWheelImpulse(float left, float right);
    void updateFromPhysics();

signals:
    void positionChanged(); // Сигнал для QML

private:
    b2Body* m_body = nullptr;
    float m_x = 400.0f;
    float m_y = 300.0f;
    float m_angle = 0.0f;
};