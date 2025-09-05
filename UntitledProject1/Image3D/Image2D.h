//Image2D.h
#pragma once

#include <QQuickVTKRenderItem.h>
#include <vtkSmartPointer.h>
#include <vtkInteractorStyleImage.h>
#include <vtkNew.h>
#include <vtkRenderWindowInteractor.h>
#include <vtkRenderer.h>
#include "SignalSlotManager.h"
#include "ImageDataManager.h"

class vtkDICOMImageReader;
class vtkImageReslice;
class vtkImageActor;
class vtkMatrix4x4;
class vtkImageMapToWindowLevelColors;

class Image2D : public QQuickVTKRenderItem
{
    Q_OBJECT

    Q_PROPERTY(bool autoResetCamera
             READ autoResetCamera
             WRITE setAutoResetCamera
             NOTIFY autoResetCameraChanged)
    Q_PROPERTY(SliceOrientation sliceOrientation
             READ sliceOrientation
             WRITE setSliceOrientation
             NOTIFY sliceOrientationChanged)

public:
    Image2D(QQuickItem* parent = nullptr);

    void init() override;
    void sync() override;
    void paint() override;
    void cleanup() override;

    enum SliceOrientation {
        Axial = 1,
        Coronal = 2,
        Sagittal = 3
    };
    Q_ENUM(SliceOrientation)

    void setSignalSlotManager(SignalSlotManager* manager);
    void updateSlice(int index);
    bool autoResetCamera() const { return m_autoReset; }
    void setAutoResetCamera(bool v);
    void loadSharedVolume();
    void prepareVTKObjects();
    void setSliceOrientation(SliceOrientation orientation);
    SliceOrientation sliceOrientation() const { return m_sliceOrientation; }
    void setSlicedDir(int setDir);
    void bindToSignalSlotManager(int Dir);
    void sliderSet(int Dir);

signals:
    void autoResetCameraChanged();
    void sliceOrientationChanged();

private slots:
   // void updateViewport();
    //void onWindowChanged(QQuickWindow*);

private:
    void checkRendererState(const char* tag = "");

    bool m_autoReset = true;
    QString m_dicomDirectory;
    int m_extent[6] = {};
    double m_spacing[3] = {};
    double m_origin[3] = {};
    int m_sliceInd = 0;

    SliceOrientation m_sliceOrientation ;
    int sliceOrientation_val = 1;

    // VTK objects
    vtkSmartPointer<vtkInteractorStyleImage> Style;
    vtkSmartPointer<vtkImageReslice> m_reslice;
    vtkSmartPointer<vtkMatrix4x4> m_resliceAxes;
    vtkSmartPointer<vtkImageActor> m_actor;
    vtkSmartPointer<vtkImageMapToWindowLevelColors> m_windowLevel;
    vtkSmartPointer<vtkRenderWindowInteractor> m_interactor;

    // flags
    bool m_actorAdded = false;

    SignalSlotManager* m_signalSlotManager = nullptr;
};
