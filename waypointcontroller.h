#ifndef WAYPOINTCONTROLLER_H
#define WAYPOINTCONTROLLER_H

#include <QObject>
#include <QVector3D>
#include <QVector>
#include <Qt3DCore/QTransform>

class WaypointController : public QObject
{
    Q_OBJECT
public:
    explicit WaypointController(Qt3DCore::QTransform *transform,
                                QObject *parent = nullptr);

    // Задать маршрут (минимум 2 точки)
    void setWaypoints(const QVector<QVector3D> &points);
    void setSpeed(float unitsPerSecond);   // скорость в единицах/сек
    void start();
    void stop();
    void setLoop(bool loop) { m_loop = loop; }

protected:
    void timerEvent(QTimerEvent *event) override;

private:
    void moveToNextSegment();

    Qt3DCore::QTransform *m_transform;
    QVector<QVector3D> m_points;
    int m_currentIndex = 0;
    int m_timerId = -1;
    float m_speed = 2.0f;      // ед./сек
    bool  m_loop = true;
    bool  m_running = false;
};

#endif // WAYPOINTCONTROLLER_H