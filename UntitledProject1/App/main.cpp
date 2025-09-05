#include <QApplication>
#include <QQmlApplicationEngine>
#include <QQmlContext>

#include "autogen/environment.h"
#include "SignalSlotManager.h"
#include "Image3D.h"
#include "Image2D.h"
#include "cone.h"
#include <QLoggingCategory>
#include <vtkAutoInit.h>
#include <QQuickVTKRenderWindow.h>
#include <QVTKOpenGLWindow.h>


VTK_MODULE_INIT(vtkRenderingOpenGL2);
VTK_MODULE_INIT(vtkRenderingVolumeOpenGL2);
//VTK_MODULE_INIT(vtkRenderingVolume);


int main(int argc, char *argv[])
{
  
    set_qt_environment();

    QQuickVTKRenderWindow::setupGraphicsBackend();

    QApplication app(argc, argv);
 

    QQmlApplicationEngine engine;
    const QUrl url(mainQmlFile);

    //SignalSlotManager *signalSlotManager =new SignalSlotManager(&app);
    SignalSlotManager *manager = SignalSlotManager::instance();
    qmlRegisterSingletonInstance("com.company.signalSlotManager", 1, 0, "SignalSlotManager", manager);
    qmlRegisterType<Image3D>("com.company.Image3D", 1, 0, "Image3D");
    qmlRegisterType<Image2D>("com.company.Image2D", 1, 0, "Image2D");
    qmlRegisterType<cone>("com.company.cone", 1, 0, "Cone");
    qmlRegisterType<QQuickVTKRenderWindow>("VTK", 9, 4, "VTKRenderWindow");
    
    QObject::connect(
                &engine, &QQmlApplicationEngine::objectCreated, &app,
                [url](QObject *obj, const QUrl &objUrl) {
        if (!obj && url == objUrl)
            QCoreApplication::exit(-1);

            qDebug() << "[App] QML Loaded. Safe to init VTK.";
    }, Qt::QueuedConnection);

    engine.addImportPath(QCoreApplication::applicationDirPath() + "/qml");
    engine.addImportPath(":/");
    engine.load(url);

    if (engine.rootObjects().isEmpty())
        return -1;    
        

    return app.exec();
}
