#include "player.h"
#include <cmath>

Player::Player(b2World* world, QObject *parent) : QObject(parent) {
    // 1. Создаем физическое тело
    b2BodyDef bodyDef;
    bodyDef.type = b2_dynamicBody; // Обязательно динамическое!
    bodyDef.position.Set(m_x / 30.0f, m_y / 30.0f);
    bodyDef.linearDamping = 3.0f;  // Трение о воздух/землю (чтобы не летал как в космосе)
    bodyDef.angularDamping = 3.0f;

    m_body = world->CreateBody(&bodyDef);

    // 2. Добавляем форму (хитбокс)
    b2PolygonShape shape;
    shape.SetAsBox(32.0f / 30.0f, 24.0f / 30.0f); // Половина ширины и высоты (64x48)

    b2FixtureDef fixtureDef;
    fixtureDef.shape = &shape;
    fixtureDef.density = 1.0f; // Плотность (влияет на массу)
    fixtureDef.friction = 0.3f;
    m_body->CreateFixture(&fixtureDef);
}

void Player::applyWheelImpulse(float left, float right) {
    if (!m_body) return;

    // Сила должна быть большой, чтобы сдвинуть тело весом в десятки килограмм
    float speedMultiplier = 1500.0f;
    float turnMultiplier = 150.0f;

    // Вектор вперед/назад
    float forward = (left + right) * speedMultiplier;
    // Крутящий момент (поворот)
    float torque = (right - left) * turnMultiplier;

    // Вычисляем направление, куда смотрит коляска
    float currentAngle = m_body->GetAngle();
    b2Vec2 direction(std::cos(currentAngle), std::sin(currentAngle));

    direction.x *= forward;
    direction.y *= forward;

    // Применяем силу к центру тела (будит тело, если оно уснуло)
    m_body->ApplyForceToCenter(direction, true);
    m_body->ApplyTorque(torque, true);
}

void Player::updateFromPhysics() {
    if (!m_body) return;

    // Конвертируем метры Box2D обратно в пиксели QML
    float newX = m_body->GetPosition().x * 30.0f;
    float newY = m_body->GetPosition().y * 30.0f;
    float newAngle = m_body->GetAngle() * (180.0f / 3.14159265f); // Радианы в градусы

    // Если позиция изменилась, обновляем переменные и дергаем QML
    if (newX != m_x || newY != m_y || newAngle != m_angle) {
        m_x = newX;
        m_y = newY;
        m_angle = newAngle;

        emit positionChanged(); // КРИТИЧЕСКИ ВАЖНО ДЛЯ QML!
    }
}