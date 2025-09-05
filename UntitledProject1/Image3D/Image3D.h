// Image3D.h
#include <QQuickVTKRenderItem.h>
#include <QString>
#include <vtkImageSliceMapper.h>
#include "SignalSlotManager.h"


class vtkGPUVolumeRayCastMapper;
class vtkSmartVolumeMapper;
class vtkVolumeProperty;
class vtkVolume;
class vtkImageData;
class vtkColorTransferFunction; 
class vtkPiecewiseFunction;  

class Image3D : public QQuickVTKRenderItem
{
  Q_OBJECT
  Q_PROPERTY(bool autoResetCamera
             READ autoResetCamera
             WRITE setAutoResetCamera
             NOTIFY autoResetCameraChanged)

public:
    explicit Image3D(QQuickItem* parent = nullptr);
    ~Image3D();

    bool autoResetCamera() const { return m_autoReset; }
    void setAutoResetCamera(bool v);
    void setSignalSlotManager(SignalSlotManager* manager);
    // void updateSlice(int index); 
    void loadSharedVolume();
    void prepareVTKObjects();
    void destroyVolumePipeline();
    void tryInitializeVTKPipeline();
    void createVolumePipeline(vtkImageData* vol);
    void shiftTransferFunctions(double shift);

  // void setDICOMFile(const QString& file);

signals:
  void autoResetCameraChanged();

public slots:
  void setShift(double shiftValue);

protected:
  void init() override;
  void sync() override;
  void paint() override;
  void cleanup() override;

private:
  bool m_autoReset = true;
  QString m_dicomDirectory;
  vtkSmartPointer<vtkGPUVolumeRayCastMapper> m_gpuMapper;
  vtkSmartPointer<vtkSmartVolumeMapper> m_volumeMapper;
  vtkSmartPointer<vtkVolumeProperty>    m_volumeProperty;
  vtkSmartPointer<vtkVolume>            m_volumeActor;
  vtkSmartPointer<vtkColorTransferFunction> m_ctf;
  vtkSmartPointer<vtkPiecewiseFunction>     m_otf;

  std::atomic<double> m_pendingShift{0.0};
  std::atomic_bool m_shiftPending{false};

  std::vector<std::array<double,6>> m_baseCtfNodes; // {x,r,g,b,mid,sharp}
  std::vector<std::array<double,4>> m_baseOtfNodes; // {x,y,mid,sharp}
//  vtkSmartPointer<vtkImagePlaneWidget>  m_planeX, m_planeY, m_planeZ;
      
  SignalSlotManager* m_signalSlotManager = nullptr;
  bool m_volumeAdded = false;
  bool m_planesAdded = false;
  int m_sliceInd = 0;
  
  vtkImageData* m_currentVolume = nullptr;


};
