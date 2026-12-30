#include "zombie.h"
#include <cmath>
#include <algorithm>
#include <QRandomGenerator>

// Колбэк для проверки обхода стен "усами"
class ZombieRayCastCallback : public b2RayCastCallback {
public:
    bool hit = false;
    float ReportFixture(b2Fixture* fixture, const b2Vec2& point,
                        const b2Vec2& normal, float fraction) override {
        if (fixture->GetBody()->GetType() == b2_staticBody) {
            hit = true;
            return fraction;
        }
        return -1.0f;
    }
};

// Колбэк для проверки прямой видимости игрока (Line of Sight)
class VisionRayCastCallback : public b2RayCastCallback {
public:
    bool blocked = false;
    float ReportFixture(b2Fixture* fixture, const b2Vec2& point,
                        const b2Vec2& normal, float fraction) override {
        if (fixture->GetBody()->GetType() == b2_staticBody) {
            blocked = true;
            return 0; // Наткнулись на стену — видимость перекрыта
        }
        return 1.0f;
    }
};

Zombie::Zombie(float startX, float startY, b2World *world, QObject *parent)
    : QObject(parent),
    m_x(startX),
    m_y(startY),
    m_width(200),
    m_height(200),
    m_angle(0.0f),
    m_speed(20.0f),
    m_lostSightTimer(0.0f),
    m_wanderTimer(0.0f),
    m_isWanderPausing(false),
    m_wanderAngle(0.0f)
{
    if (world) {
        b2BodyDef bodyDef;
        bodyDef.type = b2_dynamicBody;
        bodyDef.position.Set(startX / 32.0f, startY / 32.0f);
        bodyDef.fixedRotation = true;
        m_body = world->CreateBody(&bodyDef);

        b2CircleShape circle;
        circle.m_radius = 32.0f / 32.0f;

        b2FixtureDef fixtureDef;
        fixtureDef.shape = &circle;
        fixtureDef.density = 1.0f;
        fixtureDef.friction = 0.2f;
        fixtureDef.restitution = 0.0f;

        m_body->CreateFixture(&fixtureDef);
    }
}

Zombie::~Zombie() {
    if (m_body && m_body->GetWorld()) {
        m_body->GetWorld()->DestroyBody(m_body);
        m_body = nullptr;
    }
}

bool Zombie::checkRay(b2World *world, const b2Vec2 &start, const b2Vec2 &end) {
    if (!world) return false;
    ZombieRayCastCallback callback;
    world->RayCast(&callback, start, end);
    return callback.hit;
}

bool Zombie::checkLineOfSight(b2World *world, float targetX, float targetY) {
    if (!world) return false;

    const float scale = 32.0f;
    b2Vec2 startPos(m_x / scale, m_y / scale);
    b2Vec2 targetPos(targetX / scale, targetY / scale);

    VisionRayCastCallback callback;
    world->RayCast(&callback, startPos, targetPos);
    return !callback.blocked;
}

void Zombie::takeDamage(float amount) {
    // Если уже мертв, урон не обрабатываем
    if (m_state == ZombieState::Death) return;

    m_health -= amount;

    if (m_health <= 0.0f) {
        // Смерть
        m_state = ZombieState::Death;
        if (m_body) {
            m_body->SetLinearVelocity(b2Vec2(0.0f, 0.0f));
        }
        emit stateChanged();
        return;
    }

    // Если еще не ползет, есть шанс (например, 40%) упасть и начать ползти при получении урона
    if (m_state != ZombieState::Crawling) {
        double chance = QRandomGenerator::global()->generateDouble(); // от 0.0 до 1.0
        if (chance < 0.40) { // 40% вероятность упасть на четвереньки
            m_state = ZombieState::Crawling;
            emit stateChanged();
        }
    }
}

void Zombie::update(float dt, float targetX, float targetY, b2World *world)
{
    // Если зомби мертв — останавливаем и ничего не делаем
    if (m_state == ZombieState::Death) {
        if (m_body) {
            m_body->SetLinearVelocity(b2Vec2(0.0f, 0.0f));
        }
        return;
    }

    // 1. Синхронизируем координаты с физическим телом Box2D
    if (m_body) {
        m_x = m_body->GetPosition().x * 32.0f;
        m_y = m_body->GetPosition().y * 32.0f;
    }

    // Расчет расстояния и прямой видимости до игрока
    float dx = targetX - m_x;
    float dy = targetY - m_y;
    float distSq = dx * dx + dy * dy;
    bool inVisionRange = (distSq <= m_visionDistance * m_visionDistance);
    bool canSeePlayer = inVisionRange && checkLineOfSight(world, targetX, targetY);

    // 2. Логика погони (видем ли игрока)
    if (!m_isChasing) {
        if (canSeePlayer) {
            m_isChasing = true;
            m_lostSightTimer = 0.0f;
        }
    } else {
        if (canSeePlayer) {
            m_lostSightTimer = 0.0f;
        } else {
            m_lostSightTimer += dt;
            if (m_lostSightTimer >= 15.0f) {
                m_isChasing = false;
                m_lostSightTimer = 0.0f;
                m_wanderTimer = 0.0f;
            }
        }
    }

    // Периодически меняем множитель скорости вокруг скорости состояния (+/- ~15%)
    static float speedChangeTimer = 0.0f;
    static float targetSpeedScale = 1.0f;
    static float currentSpeedScale = 1.0f;

    speedChangeTimer -= dt;
    if (speedChangeTimer <= 0.0f) {
        speedChangeTimer = 0.6f + static_cast<float>(QRandomGenerator::global()->generateDouble()) * 0.9f;
        // Например, если скорость состояния 15, то множитель 0.85..1.15 даст ~12.75..17.25
        targetSpeedScale = 0.85f + static_cast<float>(QRandomGenerator::global()->generateDouble()) * 0.30f;
    }

    float lerpFactor = std::min(1.0f, dt * 4.0f);
    currentSpeedScale += (targetSpeedScale - currentSpeedScale) * lerpFactor;

    // Определяем текущий модификатор скорости (если ползет — скорость 35% от базовой)
    float speedMultiplier = 1.0f;
    if (m_state == ZombieState::Crawling) {
        speedMultiplier = 0.35f;
    }

    // 3. Логика движения
    if (m_isChasing) {
        float desiredAngle = std::atan2(targetY - m_y, targetX - m_x);

        // Обход препятствий усами при погоне
        if (world) {
            const float scale = 32.0f;
            b2Vec2 startPos(m_x / scale, m_y / scale);

            float rayLength = (m_state == ZombieState::Crawling) ? 1.0f : 2.0f;
            float whiskerAngle = 0.5f;

            b2Vec2 centerEnd = startPos + b2Vec2(std::cos(desiredAngle) * rayLength, std::sin(desiredAngle) * rayLength);
            b2Vec2 leftEnd   = startPos + b2Vec2(std::cos(desiredAngle - whiskerAngle) * rayLength, std::sin(desiredAngle - whiskerAngle) * rayLength);
            b2Vec2 rightEnd  = startPos + b2Vec2(std::cos(desiredAngle + whiskerAngle) * rayLength, std::sin(desiredAngle + whiskerAngle) * rayLength);

            bool hitCenter = checkRay(world, startPos, centerEnd);
            bool hitLeft   = checkRay(world, startPos, leftEnd);
            bool hitRight  = checkRay(world, startPos, rightEnd);

            if (hitCenter || hitLeft || hitRight) {
                if (hitLeft && !hitRight) {
                    desiredAngle += 0.8f;
                } else if (hitRight && !hitLeft) {
                    desiredAngle -= 0.8f;
                } else {
                    desiredAngle += 1.2f;
                }
            }
        }

        m_angle = desiredAngle;

        // Если не ползет, то состояние во время преследования — Walk
        if (m_state != ZombieState::Crawling) {
            if (m_state != ZombieState::Walk) {
                m_state = ZombieState::Walk;
                emit stateChanged();
            }
        }

        // Задаем физическую скорость с колебанием вокруг скорости состояния
        if (m_body) {
            float stateSpeed = m_speed * speedMultiplier;
            float finalSpeed = (stateSpeed * currentSpeedScale) / 32.0f;
            b2Vec2 velocity(std::cos(m_angle) * finalSpeed, std::sin(m_angle) * finalSpeed);
            m_body->SetLinearVelocity(velocity);
        }
    } else {
        // --- ЛОГИКА БЛУЖДАНИЯ (WANDERING) ---
        m_wanderTimer -= dt;

        if (m_wanderTimer <= 0.0f) {
            m_isWanderPausing = !m_isWanderPausing;

            if (m_isWanderPausing) {
                m_wanderTimer = 1.5f + static_cast<float>(QRandomGenerator::global()->generateDouble()) * 3.0f;
            } else {
                m_wanderTimer = 2.0f + static_cast<float>(QRandomGenerator::global()->generateDouble()) * 3.0f;
                m_wanderAngle = static_cast<float>(QRandomGenerator::global()->generateDouble()) * 2.0f * M_PI;
            }
        }

        if (m_isWanderPausing) {
            // Стоим (если не ползем)
            if (m_state != ZombieState::Crawling) {
                if (m_state != ZombieState::Idle) {
                    m_state = ZombieState::Idle;
                    emit stateChanged();
                }
            }
            if (m_body) {
                m_body->SetLinearVelocity(b2Vec2(0.0f, 0.0f));
            }
        } else {
            // Идем/ползем при блуждании
            if (m_state != ZombieState::Crawling) {
                if (m_state != ZombieState::Walk) {
                    m_state = ZombieState::Walk;
                    emit stateChanged();
                }
            }

            if (world) {
                const float scale = 32.0f;
                b2Vec2 startPos(m_x / scale, m_y / scale);

                float rayLength = (m_state == ZombieState::Crawling) ? 1.0f : 1.5f;
                float whiskerAngle = 0.5f;

                b2Vec2 centerEnd = startPos + b2Vec2(std::cos(m_wanderAngle) * rayLength, std::sin(m_wanderAngle) * rayLength);
                b2Vec2 leftEnd   = startPos + b2Vec2(std::cos(m_wanderAngle - whiskerAngle) * rayLength, std::sin(m_wanderAngle - whiskerAngle) * rayLength);
                b2Vec2 rightEnd  = startPos + b2Vec2(std::cos(m_wanderAngle + whiskerAngle) * rayLength, std::sin(m_wanderAngle + whiskerAngle) * rayLength);

                bool hitCenter = checkRay(world, startPos, centerEnd);
                bool hitLeft   = checkRay(world, startPos, leftEnd);
                bool hitRight  = checkRay(world, startPos, rightEnd);

                if (hitCenter || hitLeft || hitRight) {
                    m_wanderAngle += static_cast<float>(M_PI) * 0.8f;
                }
            }

            m_angle = m_wanderAngle;

            if (m_body) {
                // При блуждании скорость в два раза ниже обычной + множитель ползания + колебание
                float wanderSpeedMultiplier = (m_state == ZombieState::Crawling) ? 0.35f : 0.5f;
                float stateSpeed = m_speed * wanderSpeedMultiplier;
                float finalSpeed = (stateSpeed * currentSpeedScale) / 32.0f;
                b2Vec2 velocity(std::cos(m_angle) * finalSpeed, std::sin(m_angle) * finalSpeed);
                m_body->SetLinearVelocity(velocity);
            }
        }
    }

    emit positionChanged();
}

#include "zombie.moc"