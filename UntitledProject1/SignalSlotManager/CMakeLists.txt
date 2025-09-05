target_sources(${CMAKE_PROJECT_NAME} PUBLIC
    "SignalSlotManager.cpp"
    "SignalSlotManager.h"

)

add_library(SignalSlotManager STATIC
    SignalSlotManager.cpp
    SignalSlotManager.h
)

target_include_directories(SignalSlotManager
    PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR} 
)

target_link_libraries( SignalSlotManager PRIVATE
    Qt${QT_VERSION_MAJOR}::Core
    Qt${QT_VERSION_MAJOR}::Gui
    Qt${QT_VERSION_MAJOR}::Widgets
    Qt${QT_VERSION_MAJOR}::Quick
    Qt${QT_VERSION_MAJOR}::Qml
    Image3D)

# qt_add_qml_module(SignalSlotManager
#     URI com.company.signalSlotManager
#     VERSION 1.0
#     SOURCES
#         SignalSlotManager.cpp
#         SignalSlotManager.h
# )