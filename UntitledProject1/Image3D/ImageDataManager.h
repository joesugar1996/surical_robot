// ImageDataManager.h
#pragma once
#include <vtkSmartPointer.h>
#include <vtkImageData.h>
#include <vtkDICOMImageReader.h>
#include <QString>
#include <QDebug>

class ImageDataManager {
public:
  static ImageDataManager& instance() { static ImageDataManager i; return i; }

  vtkImageData* volume() const { return m_volume; }

  bool loadDICOM(const QString& folder) ;

private:
  ImageDataManager() = default;
  vtkSmartPointer<vtkImageData> m_volume;
};