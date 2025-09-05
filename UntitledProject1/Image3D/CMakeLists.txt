target_sources(${CMAKE_PROJECT_NAME} PUBLIC
    "Image3D.cpp"
    "Image3D.h"
    "Image2D.cpp"
    "Image2D.h"
    "cone.cpp"
    "cone.h"
    "ImageDataManager.cpp"
    "ImageDataManager.h"
    

)

add_library(Image3D STATIC
    Image3D.cpp
    Image3D.h
    Image2D.cpp
    Image2D.h
    cone.cpp
    cone.h
    ImageDataManager.cpp
    ImageDataManager.h
)
target_include_directories(Image3D
    PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR} 
)

target_link_libraries( Image3D PUBLIC
    Qt${QT_VERSION_MAJOR}::Core
    Qt${QT_VERSION_MAJOR}::Gui
    Qt${QT_VERSION_MAJOR}::Widgets
    Qt${QT_VERSION_MAJOR}::Quick
    Qt${QT_VERSION_MAJOR}::Qml
    VTK::CommonCore
    VTK::CommonColor
    VTK::ChartsCore
    VTK::RenderingContextOpenGL2
    VTK::GUISupportQtQuick
    VTK::InteractionStyle
    VTK::RenderingFreeType
    VTK::ImagingColor
    VTK::IOImage
    VTK::InteractionImage
    VTK::RenderingVolumeOpenGL2
    VTK::RenderingVolume 
    VTK::InteractionWidgets     
    SignalSlotManager
    )

vtk_module_autoinit(
  TARGETS Image3D
  MODULES
    VTK::RenderingOpenGL2
    VTK::InteractionStyle
    VTK::GUISupportQtQuick
)

# qt_add_qml_module(Image3D
#     URI Image3D
#     VERSION 1.0
#     SOURCES
#         Image3D.cpp
#         Image3D.h
# )