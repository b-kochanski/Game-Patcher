#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QVariant>
#include "src/patcher/PatchController.hpp"

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);

    QQmlApplicationEngine engine;

    CPatchController patchController;

    QObject::connect(&engine, &QQmlApplicationEngine::objectCreationFailed, &app, []() { QCoreApplication::exit(-1); }, Qt::QueuedConnection);
    engine.setInitialProperties({ { "patchController", QVariant::fromValue(&patchController)}});
    engine.loadFromModule("GamePatcher", "Main");

    return QGuiApplication::exec();
}
