//volumeScreen.qml
import QtQuick
import QtQuick.Controls
import QtQuick.Dialogs
import UntitledProject1
import com.company.Image3D 1.0
import com.company.Image2D 1.0
import com.company.cone 1.0
import com.company.signalSlotManager 1.0
import VTK 9.4


Window {
    id: volumeScreenWindow
    width: 900
    height: 700
    visible: true    // <- 重要：要顯示
   // title: "Volume View"


   VTKRenderWindow {
            z: 1
            id: vtkwindow
            width: parent.width
            height: parent.height
            anchors.centerIn: parent
        }

        Image3D {
            id: image2d1
            // x: parent.width * 0.05     
            // y: parent.height * 0.05
            width: parent.width
            height: parent.height
            renderWindow: vtkwindow
            autoResetCamera: true


        }

        Slider {
        id: scalerShift
        z:1
        width: parent.width
        from: -100
        to: 1000
        stepSize: 1
        onValueChanged: {
            SignalSlotManager.scalerShift = value
        }
    }

}