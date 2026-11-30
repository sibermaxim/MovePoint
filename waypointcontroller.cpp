#include "waypointcontroller.h"
#include <QTimerEvent>
#include <QElapsedTimer>
#include <QtMath>

WaypointController::WaypointController(Qt3DCore::QTransform *transform,
                                       QObject *parent)
    : QObject(parent)
    , m_transform(transform)
{
}

void WaypointController::setWaypoints(const QVector<QVector3D> &points)
{
    m_points = points;
    m_currentIndex = 0;
    if (!m_points.isEmpty())
        m_transform->setTranslation(m_points.first());
}

void WaypointController::setSpeed(float unitsPerSecond)
{
    m_speed = qMax(0.01f, unitsPerSecond);
}

void WaypointController::start()
{
    if (m_running || m_points.size() < 2)
        return;
    m_running = true;
    // ~60 кадров/сек
    m_timerId = startTimer(16);
}

void WaypointController::stop()
{
    if (m_timerId != -1) {
        killTimer(m_timerId);
        m_timerId = -1;
    }
    m_running = false;
}

void WaypointController::timerEvent(QTimerEvent *event)
{
    if (event->timerId() != m_timerId)
        return;

    const float dt = 0.016f; // ≈ шаг таймера

    QVector3D pos = m_transform->translation();

    // Остаток пути за этот кадр
    float remaining = m_speed * dt;

    while (remaining > 0.0f) {
        if (m_currentIndex + 1 >= m_points.size()) {
            if (m_loop)
                m_currentIndex = 0;
            else {
                stop();
                return;
            }
        }

        const QVector3D target = m_points.at(m_currentIndex + 1);
        QVector3D toTarget = target - pos;
        float dist = toTarget.length();

        if (dist <= remaining) {
            // Дошли до точки — переходим к следующей
            pos = target;
            remaining -= dist;
            ++m_currentIndex;
        } else {
            // Двигаемся в направлении цели
            pos += toTarget.normalized() * remaining;
            remaining = 0.0f;
        }
    }

    m_transform->setTranslation(pos);
}