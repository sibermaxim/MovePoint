#include <QGuiApplication>
#include <Qt3DExtras/Qt3DWindow>
#include <Qt3DExtras/QCuboidMesh>
#include <Qt3DExtras/QPhongMaterial>
#include <Qt3DExtras/QOrbitCameraController>
#include <Qt3DCore/QEntity>
#include <Qt3DCore/QTransform>
#include <Qt3DRender/QCamera>
#include <Qt3DRender/QPointLight>
#include <Qt3DExtras/QForwardRenderer>

#include "waypointcontroller.h"

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);

    Qt3DExtras::Qt3DWindow view;
    view.defaultFrameGraph()->setClearColor(QColor(QRgb(0x202020)));

    // ---- Корневая сущность ----
    auto *root = new Qt3DCore::QEntity;

    // ---- Камера ----
    auto *camera = view.camera();
    camera->lens()->setPerspectiveProjection(45.0f, 16.0f/9.0f, 0.1f, 1000.0f);
    camera->setPosition(QVector3D(0, 8, 18));
    camera->setViewCenter(QVector3D(0, 0, 0));

    auto *camController = new Qt3DExtras::QOrbitCameraController(root);
    camController->setCamera(camera);
    camController->setLinearSpeed(50.0f);
    camController->setLookSpeed(180.0f);

    // ---- Свет ----
    auto *lightEntity = new Qt3DCore::QEntity(root);
    auto *light = new Qt3DRender::QPointLight(lightEntity);
    light->setColor("white");
    light->setIntensity(1.0f);
    auto *lightTransform = new Qt3DCore::QTransform(lightEntity);
    lightTransform->setTranslation(QVector3D(10, 20, 10));
    lightEntity->addComponent(light);
    lightEntity->addComponent(lightTransform);

    // ---- Куб, который будет двигаться ----
    auto *cubeEntity = new Qt3DCore::QEntity(root);
    auto *cubeMesh = new Qt3DExtras::QCuboidMesh(cubeEntity);
    cubeMesh->setXExtent(1.0f);
    cubeMesh->setYExtent(1.0f);
    cubeMesh->setZExtent(1.0f);

    auto *cubeMaterial = new Qt3DExtras::QPhongMaterial(cubeEntity);
    cubeMaterial->setDiffuse(QColor(QRgb(0x40a0ff)));

    auto *cubeTransform = new Qt3DCore::QTransform(cubeEntity);

    cubeEntity->addComponent(cubeMesh);
    cubeEntity->addComponent(cubeMaterial);
    cubeEntity->addComponent(cubeTransform);

    // ---- Точки маршрута (waypoints) ----
    QVector<QVector3D> waypoints = {
        {  0, 0,  0 },
        {  5, 0,  0 },
        {  5, 0,  5 },
        {  0, 0,  5 },
        {  0, 2,  0 },
        {  5, 2,  5 },
        {  0, 2,  5 }
    };

    // ---- Контроллер движения ----
    auto *mover = new WaypointController(cubeTransform, &app);
    mover->setWaypoints(waypoints);
    mover->setSpeed(3.0f);   // 3 единицы в секунду
    mover->setLoop(true);
    mover->start();

    // ---- Показ ----
    view.setRootEntity(root);
    view.show();

    return app.exec();
}