//Image2D.cpp
#include "Image2D.h"

#include <vtkDICOMImageReader.h>
#include <vtkSmartPointer.h>
#include <vtkImageReslice.h>
#include <vtkImageActor.h>
#include <vtkRenderer.h>
#include <vtkRenderWindow.h>
#include <vtkMatrix4x4.h>
#include <vtkImageMapToWindowLevelColors.h>
#include <vtkImageData.h>
#include <vtkImageMapper3D.h>
#include <vtkInteractorStyleImage.h>

#include <QDateTime>

#define TRACE_CALL() \
    qDebug() << "[TRACE]" << QDateTime::currentDateTime().toString("hh:mm:ss.zzz") \
             << __FUNCTION__ << "this =" << this;

Image2D::Image2D(QQuickItem* parent)
    : QQuickVTKRenderItem(parent)
{
    setAcceptedMouseButtons(Qt::AllButtons);

     QObject::connect(SignalSlotManager::instance(), &SignalSlotManager::volumeLoaded,
                   this, [this]{ loadSharedVolume(); });

    prepareVTKObjects(); 

}

void Image2D::prepareVTKObjects()
{
    m_reslice = vtkSmartPointer<vtkImageReslice>::New();
    m_actor = vtkSmartPointer<vtkImageActor>::New();
    m_resliceAxes = vtkSmartPointer<vtkMatrix4x4>::New();
    m_windowLevel = vtkSmartPointer<vtkImageMapToWindowLevelColors>::New();
    m_interactor = vtkSmartPointer<vtkRenderWindowInteractor>::New();
    Style = vtkSmartPointer<vtkInteractorStyleImage>::New();
    //TRACE_CALL();
}


void Image2D::init()
{
    QQuickVTKRenderItem::init();
    setSlicedDir(sliceOrientation_val);
    vtkRenderer* ren = this->renderer();
    vtkRenderWindow* rw = this->renderWindow()->renderWindow();

    if (!ren) {
        qWarning() << "[Image2D] No renderWindow assigned to this Image2D instance.";
        return;
    }

    ren->SetBackground(0, 0, 0);

    setSlicedDir(sliceOrientation_val);
    m_reslice->SetOutputDimensionality(2);
    m_reslice->SetResliceAxes(m_resliceAxes);
    m_reslice->SetInterpolationModeToLinear();

    vtkRenderWindowInteractor* interactor = rw->GetInteractor();     
    Style->SetInteractionModeToImage2D();          
    interactor->SetInteractorStyle(Style);

}

void Image2D::sync()
{
    QQuickVTKRenderItem::sync();
    if (m_autoReset) {
    renderer()->ResetCamera();
    m_autoReset = false;
    emit autoResetCameraChanged();
  }
        update();
}

void Image2D::paint()
{
    QQuickVTKRenderItem::paint();
}

void Image2D::cleanup()
{

    vtkRenderer* ren = this->renderer();
    if (ren && m_actor) {
        ren->RemoveActor(m_actor);
    }
    QQuickVTKRenderItem::cleanup();
}


void Image2D::setAutoResetCamera(bool v)
{
    if (m_autoReset == v) return;
    m_autoReset = v;
    emit autoResetCameraChanged();
    qDebug()<<"setAutoResetCamera:"<< v;
}

void Image2D::updateSlice(int index)
{

    //TRACE_CALL();
   int imin, imax;
    if (m_sliceOrientation == Axial) {
        imin = m_extent[4]; imax = m_extent[5];
    } else if (m_sliceOrientation == Coronal) {
        imin = m_extent[2]; imax = m_extent[3];
    } else { // Sagittal
        imin = m_extent[0]; imax = m_extent[1];
    }
    index = std::clamp(index, imin, imax);
    m_sliceInd = index;

    this->update();

}

void Image2D::setSignalSlotManager(SignalSlotManager* manager) {
    m_signalSlotManager = manager;
}

void Image2D::loadSharedVolume(){
    //TRACE_CALL();
 
    qDebug() << "[Image2D] 使用已載入的 DICOM 影像, instance:" << this;
    
    auto vol = ImageDataManager::instance().volume();
    if (!vol){
        qWarning() << "[Image2D] No DICOM data found in" << m_dicomDirectory;
        return;
    } 

    std::copy(vol->GetExtent(),
              vol->GetExtent() + 6,
              m_extent);

    std::copy(vol->GetSpacing(),
              vol->GetSpacing() + 3,
              m_spacing);

    std::copy(vol->GetOrigin(),
              vol->GetOrigin() + 3,
              m_origin);

    qDebug() << "[Image2D] DICOM initial done!";

    qDebug() << "[DICOM] Extent: "
             << m_extent[0] << m_extent[1]
             << m_extent[2] << m_extent[3]
             << m_extent[4] << m_extent[5];

    sliderSet(sliceOrientation_val);

    m_windowLevel->SetInputData(vol);
    m_windowLevel->SetWindow(200);
    m_windowLevel->SetLevel(100);
    m_windowLevel->Update();

    m_reslice->SetInputConnection(m_windowLevel->GetOutputPort());

    double center[3] = {
    m_origin[0] + m_spacing[0] * 0.5 * (m_extent[0] + m_extent[1]),
    m_origin[1] + m_spacing[1] * 0.5 * (m_extent[2] + m_extent[3]),
    m_origin[2] + m_spacing[2] * 0.5 * (m_extent[4] + m_extent[5])
    };

    static const double AX[16] = {1,0,0,0, 0,1,0,0, 0,0,1,0, 0,0,0,1};
    static const double CO[16] = {1,0,0,0, 0,0,1,0, 0,-1,0,0, 0,0,0,1};
    static const double SA[16] = {0,0,1,0, 1,0,0,0, 0,1,0,0, 0,0,0,1};
    m_resliceAxes->DeepCopy(m_sliceOrientation==Axial ? AX :
                            m_sliceOrientation==Coronal ? CO : SA);

    m_resliceAxes->SetElement(0,3, center[0]);
    m_resliceAxes->SetElement(1,3, center[1]);
    m_resliceAxes->SetElement(2,3, center[2]);
        
    m_actor->GetMapper()->SetInputConnection(m_reslice->GetOutputPort());
    
    if ( renderer()) {
        renderer()->AddActor(m_actor);
        renderer()->ResetCamera();
    } 
    update();

}

void Image2D::setSliceOrientation(SliceOrientation orientation)
{
    //TRACE_CALL();
    if (orientation == m_sliceOrientation) return;
    m_sliceOrientation = orientation;

    qDebug() << "[Image2D] setSliceOrientation called with value:" << static_cast<int>(orientation);
    sliceOrientation_val = static_cast<int>(orientation);

    m_resliceAxes->Identity();
    if (orientation == Axial) {
        m_resliceAxes->SetElement(2, 3, m_sliceInd);
    } else if (orientation == Coronal) {

        m_resliceAxes->SetElement(0, 0, 1); // X
        m_resliceAxes->SetElement(1, 0, 0);
        m_resliceAxes->SetElement(2, 0, 0);

        m_resliceAxes->SetElement(0, 1, 0); // Y
        m_resliceAxes->SetElement(1, 1, 0);
        m_resliceAxes->SetElement(2, 1, 1); // Z

        m_resliceAxes->SetElement(0, 2, 0); // Z
        m_resliceAxes->SetElement(1, 2, -1); // negative Y
        m_resliceAxes->SetElement(2, 2, 0);

        
    } else if (orientation == Sagittal) {

        m_resliceAxes->SetElement(0, 0, 0); // X
        m_resliceAxes->SetElement(1, 0, 1);
        m_resliceAxes->SetElement(2, 0, 0);

        m_resliceAxes->SetElement(0, 1, 0); // Y
        m_resliceAxes->SetElement(1, 1, 0);
        m_resliceAxes->SetElement(2, 1, 1);

        m_resliceAxes->SetElement(0, 2, 1); // Z
        m_resliceAxes->SetElement(1, 2, 0);
        m_resliceAxes->SetElement(2, 2, 0);
    }

    bindToSignalSlotManager(sliceOrientation_val);

    emit sliceOrientationChanged();
    update();
}

void Image2D::setSlicedDir(int setDir){
    switch (setDir)
    {
        case 1:
            m_resliceAxes->SetElement(2, 3, m_sliceInd);
      
            break;

        case 2:
            m_resliceAxes->SetElement(1, 3, m_sliceInd);   
        
            break;
        case 3:
            m_resliceAxes->SetElement(0, 3, m_sliceInd); 

            break;
        default:
            qDebug()<<"SliceOrientation WRONG !!!!!!";
    }

}

void Image2D::checkRendererState(const char* tag )
{
    vtkRenderer* ren = this->renderer();
    vtkRenderWindow* rw = (this->renderWindow() && this->renderWindow()->renderWindow()) ? this->renderWindow()->renderWindow() : nullptr;
    qDebug() << "[Image2D::check] " << tag << " this=" << this
             << " renderWindow()=" << this->renderWindow()
             << " nativeRW=" << rw
             << " renderer()=" << ren;
    if (ren) {
        double vp[4];
        ren->GetViewport(vp);
        qDebug() << "  viewport:" << vp[0] << vp[1] << vp[2] << vp[3]
                 << "actors:" << ren->GetActors()->GetNumberOfItems();
    }
}

void Image2D::bindToSignalSlotManager(int Dir){

    auto mgr = SignalSlotManager::instance();
    if (!mgr) return;

    switch (Dir)
    {
        case 1:{
            connect(mgr, &SignalSlotManager::axialSliceChanged, this, [this](int v){
            int zmin = m_extent[4], zmax = m_extent[5];
            if (zmin <= zmax) v = std::clamp(v, zmin, zmax);
            updateSlice(v); 
            });
            break;
        }
          
        case 2:{
            connect(mgr, &SignalSlotManager::coronalSliceChanged, this, [this](int v){
            int ymin = m_extent[2], ymax = m_extent[3];
            if (ymin <= ymax) v = std::clamp(v, ymin, ymax);
            updateSlice(v);
            });  
            break;       
        }
            
        case 3:{
            connect(mgr, &SignalSlotManager::sagittalSliceChanged, this, [this](int v){
            int xmin = m_extent[0], xmax = m_extent[1];
            if (xmin <= xmax) v = std::clamp(v, xmin, xmax);
            updateSlice(v);
            }); 
            break;
        }
            

        default:
            qDebug()<<"SLIDER WRONG !!!!!!";
    }

}

void Image2D::sliderSet(int Dir){

    auto mgr = SignalSlotManager::instance();
    if (!mgr) return;

    switch (Dir)
    {
        case 1:{
            int zmin = m_extent[4], zmax = m_extent[5];
            mgr->setAxialSliceMin(zmin);
            mgr->setAxialSliceMax(zmax);
            mgr->setAxialSlice((zmin + zmax) / 2);      
            break;
        }
            

        case 2:{
            int ymin = m_extent[2], ymax = m_extent[3];
            mgr->setCoronalSliceMin(ymin);
            mgr->setCoronalSliceMax(ymax);
            mgr->setCoronalSlice((ymin + ymax) / 2);           
            break;
        }
            
        case 3:{
            int xmin = m_extent[0], xmax = m_extent[1];
            mgr->setSagittalSliceMin(xmin);
            mgr->setSagittalSliceMax(xmax);
            mgr->setSagittalSlice((xmin + xmax) / 2);
            break;
        }
            
        default:
            qDebug()<<" WRONG !!!!!!";
    }


}