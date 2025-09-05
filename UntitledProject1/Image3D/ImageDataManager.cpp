// ImageDataManager.cpp
#include "ImageDataManager.h"

 bool ImageDataManager:: loadDICOM(const QString& folder) 
 {
    auto r = vtkSmartPointer<vtkDICOMImageReader>::New();
    r->SetDirectoryName(folder.toUtf8().constData());
    r->Update();
    m_volume = r->GetOutput();
    if (!m_volume || m_volume->GetDimensions()[0] == 0) {
      qWarning() << "[ImageDataManager] Load failed:" << folder;
      m_volume = nullptr;
      return false;
    }
    qInfo() << "[ImageDataManager] Loaded DICOM from" << folder;
    return true;
  }