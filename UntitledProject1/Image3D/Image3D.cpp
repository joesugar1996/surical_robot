//Image3D.cpp

#include "Image3D.h"

#include <vtkGPUVolumeRayCastMapper.h>
#include <vtkSmartVolumeMapper.h>
#include <vtkVolumeProperty.h>
#include <vtkColorTransferFunction.h>
#include <vtkPiecewiseFunction.h>
#include <vtkVolume.h>
#include <vtkNew.h>
#include <vtkRenderWindow.h>
#include <vtkRenderWindowInteractor.h>
#include <vtkRenderer.h>
#include <vtkImageData.h>

#include "ImageDataManager.h"
#include "SignalSlotManager.h"

#include <QDebug>
#include <QMetaObject>

Image3D::Image3D(QQuickItem* parent)
  : QQuickVTKRenderItem(parent)
{
  setAcceptedMouseButtons(Qt::AllButtons);

  QObject::connect(SignalSlotManager::instance(), &SignalSlotManager::volumeLoaded,
                   this, [this]{ loadSharedVolume(); });

  QObject::connect(SignalSlotManager::instance(), &SignalSlotManager::scalerShiftChanged,
                   this, [this]() {
                     double v = SignalSlotManager::instance()->scalerShift();
                      m_pendingShift.store(v);
                      m_shiftPending.store(true);
                   });

  prepareVTKObjects();
}

Image3D::~Image3D()
{
  destroyVolumePipeline();
}

void Image3D::prepareVTKObjects()
{

}

void Image3D::setSignalSlotManager(SignalSlotManager* manager) {
  m_signalSlotManager = manager;
}

void Image3D::init()
{
  QQuickVTKRenderItem::init();
  vtkRenderer* ren = this->renderer();
  // try to initialize if volume already loaded
  tryInitializeVTKPipeline();
  ren->SetBackground(0.2, 0.2, 0.4);
}

void Image3D::tryInitializeVTKPipeline()
{
  // ensure render resources available
  vtkRenderer* ren = renderer();

  vtkRenderWindow* rw = (this->renderWindow() && this->renderWindow()->renderWindow())
                        ? this->renderWindow()->renderWindow() : nullptr;
  vtkRenderWindowInteractor* interactor = rw ? rw->GetInteractor() : nullptr;

  if (!ren || !rw || !interactor) {
    qDebug() << "[Image3D] render resources not ready yet.";
    return;
  }

  vtkImageData* vol = ImageDataManager::instance().volume();
  if (!vol) {
    qDebug() << "[Image3D] volume not available yet.";
    return;
  }

  // If we already created pipeline for this same volume, skip
  if (m_volumeAdded && m_currentVolume == vol) {
    return;
  }

  // destroy previous pipeline if any
  if (m_volumeAdded) {
    destroyVolumePipeline();
    m_currentVolume = nullptr;
  }

  // create pipeline now (safe: render resources + volume available)
  createVolumePipeline(vol);
  m_currentVolume = vol;
}

void Image3D::createVolumePipeline(vtkImageData* vol)
{
  vtkRenderer* ren = renderer();
  if (!ren) return;

  // create GPU mapper (assign to member)
  m_gpuMapper = vtkSmartPointer<vtkGPUVolumeRayCastMapper>::New();
  m_ctf = vtkSmartPointer<vtkColorTransferFunction>::New();
  m_otf = vtkSmartPointer<vtkPiecewiseFunction>::New();
  m_gpuMapper->SetInputData(vol);
  m_gpuMapper->SetSampleDistance(0.5); // tune later

  // example TF points (adjust to your HU range)
  m_ctf->AddRGBPoint(-1024, 0.0, 0.0, 0.0);
  m_ctf->AddRGBPoint(-300, 0.5, 0.2, 0.2);
  m_ctf->AddRGBPoint(0,     0.9, 0.6, 0.5);
  m_ctf->AddRGBPoint(400,   1.0, 0.9, 0.9);

  m_otf->AddPoint(-1024, 0.0);
  m_otf->AddPoint(-300, 0.0);
  m_otf->AddPoint(0,     0.02);
  m_otf->AddPoint(400,   0.5);
  m_otf->AddPoint(1000,  0.8);

  m_baseCtfNodes.clear();
  int nC = m_ctf->GetSize();
  for (int i = 0; i < nC; ++i) {
    double node[6] = {0};
    m_ctf->GetNodeValue(i, node); // 注意 VTK 版本 node 長度差異，這邊預期 6
    m_baseCtfNodes.push_back({ node[0], node[1], node[2], node[3], node[4], node[5] });
  }

  m_baseOtfNodes.clear();
  int nO = m_otf->GetSize();
  for (int i = 0; i < nO; ++i) {
    double node[4] = {0};
    m_otf->GetNodeValue(i, node); // 預期 4
    m_baseOtfNodes.push_back({ node[0], node[1], node[2], node[3] });
  }

  // volume property
  m_volumeProperty = vtkSmartPointer<vtkVolumeProperty>::New();
  m_volumeProperty->SetColor(m_ctf.GetPointer());
  m_volumeProperty->SetScalarOpacity(m_otf.GetPointer());
  m_volumeProperty->ShadeOn();
  m_volumeProperty->SetInterpolationTypeToLinear();

  // volume actor
  m_volumeActor = vtkSmartPointer<vtkVolume>::New();
  m_volumeActor->SetMapper(m_gpuMapper);
  m_volumeActor->SetProperty(m_volumeProperty);

  // add to renderer
  ren->AddVolume(m_volumeActor);
  ren->ResetCamera();
  m_volumeAdded = true;

  qDebug() << "[Image3D] volume pipeline created and added to renderer.";
}

void Image3D::sync()
{
  QQuickVTKRenderItem::sync();

  // try initialize pipeline if needed (volume might be loaded after init)
  tryInitializeVTKPipeline();

    if (m_shiftPending.load(std::memory_order_acquire) && m_volumeAdded && m_volumeProperty) {
    double shift = m_pendingShift.load(std::memory_order_relaxed);
    m_shiftPending.store(false, std::memory_order_release);
    shiftTransferFunctions(shift); // 只修改 TF / property，不呼叫 Render()
  }

  if (m_autoReset) {
    renderer()->ResetCamera();
    m_autoReset = false;
    emit autoResetCameraChanged();
  }

  //update();
}

void Image3D::paint()
{
  QQuickVTKRenderItem::paint();
}

void Image3D::loadSharedVolume()
{
  qDebug() << "[Image3D] loadSharedVolume called.";
  tryInitializeVTKPipeline();
}

void Image3D::destroyVolumePipeline()
{
  if (!m_volumeAdded) return;

  if (renderer() && m_volumeActor) {
    renderer()->RemoveVolume(m_volumeActor);
  }

  m_volumeActor = nullptr;
  m_volumeProperty = nullptr;
  m_gpuMapper = nullptr;
  m_volumeMapper = nullptr;
  m_ctf = nullptr;
  m_otf = nullptr;

  m_volumeAdded = false;
  qDebug() << "[Image3D] volume pipeline destroyed.";
}

void Image3D::shiftTransferFunctions(double shift)
{
  if (!m_ctf || !m_otf || !m_volumeProperty) return;
  

   if (m_baseCtfNodes.empty() || m_baseOtfNodes.empty()) {
    static bool warnedOnce = false;
    if (!warnedOnce) {
      qDebug() << "[shiftTransferFunctions] base nodes empty — did you call createVolumePipeline()?";
      warnedOnce = true; 
    }
    return;
  }

  vtkNew<vtkColorTransferFunction> newCtf;
  vtkNew<vtkPiecewiseFunction> newOtf;

  //m_baseCtfNodes.clear();

  for (int i = 0; i < m_baseCtfNodes.size(); ++i) {
    const auto &node = m_baseCtfNodes[i]; // GetNodeValue 輸出格式: {x, r, g, b, midpoint, sharpness} 或依版本
 //   m_ctf->GetNodeValue(i, node);
    double x = node[0] + shift;

    qDebug().noquote() << QString("[CTF] idx=%1 oldX=%2 r=%3 g=%4 b=%5 -> newX=%6")
                         .arg(i)                    
                         .arg(node[0], 0, 'f', 3)
                         .arg(node[1], 0, 'f', 3)
                         .arg(node[2], 0, 'f', 3)
                         .arg(node[3], 0, 'f', 3)
                         .arg(x, 0, 'f', 3);


    newCtf->AddRGBPoint(x, node[1], node[2], node[3]);
  }

  
  for (int i = 0; i < m_baseOtfNodes.size(); ++i) {
    const auto &node = m_baseOtfNodes[i];
 //   m_otf->GetNodeValue(i, node); // {x, y, mid, sharp}
    double x = node[0] + shift;

       qDebug().noquote() << QString("[OTF] idx=%1 oldX=%2 y=%3 -> newX=%4")
                         .arg(i)                    
                         .arg(node[0], 0, 'f', 3)
                         .arg(node[1], 0, 'f', 3)
                         .arg(x, 0, 'f', 3);

    newOtf->AddPoint(x, node[1]);
  }

  // 把成員換成新的（DeepCopy 也可）
  m_ctf = vtkSmartPointer<vtkColorTransferFunction>::New();
  m_ctf->DeepCopy(newCtf.GetPointer());
  m_otf = vtkSmartPointer<vtkPiecewiseFunction>::New();
  m_otf->DeepCopy(newOtf.GetPointer());

  // 設回 volume property（在 render thread 執行是安全的）
  m_volumeProperty->SetColor(m_ctf);
  m_volumeProperty->SetScalarOpacity(m_otf);

  qDebug() << "[shiftTransferFunctions] applied shift =" << shift;

}

void Image3D::setShift(double shiftValue)
{
  m_pendingShift.store(shiftValue);
  m_shiftPending.store(true);
  QMetaObject::invokeMethod(this, "update", Qt::QueuedConnection);
}



void Image3D::cleanup()
{
  destroyVolumePipeline();
  QQuickVTKRenderItem::cleanup();
}

void Image3D::setAutoResetCamera(bool v)
{
  if (m_autoReset == v) return;
  m_autoReset = v;
  emit autoResetCameraChanged();
}
