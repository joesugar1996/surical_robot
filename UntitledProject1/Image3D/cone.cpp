// cone.cpp
#include "cone.h"
#include <vtkGenericOpenGLRenderWindow.h>
#include <vtkRenderer.h>
#include <vtkDICOMImageReader.h>
#include <vtkImageViewer2.h>
#include <vtkConeSource.h>
#include <vtkPolyDataMapper.h>
#include <vtkActor.h>

cone::cone(QQuickItem* parent)
  : QQuickVTKRenderItem(parent)
{
  // 如果你需要鼠标交互可以改为 QQuickVTKInteractiveWidget
  setAcceptedMouseButtons(Qt::AllButtons);

  // 这里用原生指针，新建 VTK 对象
  m_cone   = vtkConeSource::New();
  m_mapper = vtkPolyDataMapper::New();
  m_actor  = vtkActor::New();

  // 预设管线参数
  m_cone->SetHeight(2.0);
  m_cone->SetRadius(1.0);
  m_cone->SetResolution(32);
}

cone::~cone()
{
  // 对应 New() 需要 Delete()
  m_cone->Delete();
  m_mapper->Delete();
  m_actor->Delete();
}

void cone::init()
{
    // 1) 先让父类把 RenderWindow/GL Context 都准备好
    QQuickVTKRenderItem::init();

    // 2) 再安全地获取 renderer()，搭建 VTK 管线
    vtkRenderer* ren = renderer();
    if (!ren) {
        qWarning() << "cone::init(): renderer() == nullptr";
        return;
    }
    m_mapper->SetInputConnection(m_cone->GetOutputPort());
    m_actor->SetMapper(m_mapper);
    ren->AddActor(m_actor);
    ren->SetGradientBackground(true);
    ren->SetBackground(0.3,0.3,0.5);
    ren->SetBackground2(0.1,0.1,0.3);
}

void cone::sync()
{
    // 父类 sync()（通常空实现），确保状态正确
    QQuickVTKRenderItem::sync();

    // 同步 QML 属性
    if (m_autoReset) {
        renderer()->ResetCamera();
        m_autoReset = false;
        emit autoResetCameraChanged();
    }
    update();  // 通知 QtQuick 下一帧要调用 paint()
}



void cone::paint()
{
    // 真正触发一次 vtkRenderWindow::Render()
    QQuickVTKRenderItem::paint();
}

void cone::cleanup()
{
    // 父类 cleanup()
    QQuickVTKRenderItem::cleanup();
    // …如果有额外资源，这里释放…
}
void cone::setAutoResetCamera(bool v)
{
  if (m_autoReset == v) return;
  m_autoReset = v;
  emit autoResetCameraChanged();
}
