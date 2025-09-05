// cone.h
#pragma once

#include <QQuickVTKRenderItem.h>

class vtkConeSource;
class vtkPolyDataMapper;
class vtkActor;

class cone : public QQuickVTKRenderItem
{
  Q_OBJECT
  Q_PROPERTY(bool autoResetCamera
             READ autoResetCamera
             WRITE setAutoResetCamera
             NOTIFY autoResetCameraChanged)

public:
  explicit cone(QQuickItem* parent=nullptr);
  ~cone();
bool autoResetCamera() const { return m_autoReset; }
  void setAutoResetCamera(bool v);

signals:
  void autoResetCameraChanged();

protected:
    void init() override;
    void sync() override;
    void paint() override;
    void cleanup() override;

private:
  bool m_autoReset = true;

  vtkConeSource*     m_cone   = nullptr;
  vtkPolyDataMapper* m_mapper = nullptr;
  vtkActor*          m_actor  = nullptr;
};
