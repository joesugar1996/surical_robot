//Screen01.qml

import QtQuick
import QtQuick.Controls
import QtQuick.Dialogs
import UntitledProject1
import com.company.Image3D 1.0
import com.company.Image2D 1.0
import com.company.cone 1.0
import com.company.signalSlotManager 1.0
import VTK 9.4





Rectangle {    

    width: Constants.width
    height: Constants.height
    color:"transparent"//"#040b15"//
    clip: false 
    z: 0
   
    Text {
        color: "#ffffff"
        text: SignalSlotManager.x
        font.pointSize: 19
        z: 1
        anchors.verticalCenterOffset: -337
        anchors.horizontalCenterOffset: 741
        anchors.centerIn: parent
        font.family: Constants.font.family
    }

    MyButton {
        id: filedialogButton
        x: 1565
        y: 68
        z: 1
        width: 295
        height: 50
        text: qsTr("DICOM import")
        Connections {
           // target: call_backend_button
            function onClicked() {
                myFolderDialog.open()
            }
        }
    }
    FolderDialog 
    {
        id: myFolderDialog
        title: qsTr("Select an image file")
        currentFolder: "file:///C:/DICOM"

        onAccepted: {
            console.log("Selected folder:", myFolderDialog.selectedFolder.toString())
            const path = myFolderDialog.selectedFolder.toString();
            SignalSlotManager.loadDICOM(path)
        }
    }

    MyButton {
        id: button3
        x: 1565
        y: 771
        z: 1
        width: 295
        height: 50
        text: qsTr("Button3")
        Connections {
            //target: call_backend_button
            function onClicked() {
                SignalSlotManager.x = "Button3"
            }
        }
    }

    MyButton {
        id: button1
        x: 1565
        y: 883
        z: 1
        width: 295
        height: 50
        text: qsTr("Button1")
        Connections {
            //target: call_backend_button
            function onClicked() {
                SignalSlotManager.processCommand(123, 456, 789)
            }
        }
    }

    MyButton {
        id: button2
        x: 1565
        y: 939
        z: 1
        width: 295
        height: 50
        text: qsTr("Button2")
        font.pointSize: 11
        font.bold: true
        Connections {
            //target: call_backend_button
            function onClicked() {
                SignalSlotManager.x = "Button2"
            }
        }
    }

    MyButton {
        id: button
        x: 1565
        y: 995
        z: 1
        width: 295
        height: 50
        text: qsTr("Button")
        Connections {
            //target: call_backend_button
            function onClicked() {
                SignalSlotManager.x = "Hello Button"
            }
        }
    }

    MyButton {
        id: myButton2
        x: 1565
        y: 827
        width: 295
        height: 50
    }



    Rectangle {
        id: rectangle
        x: 1507
        y: 0
        width: 413
        height: 1080
        color: "#16122b"
    }




    // RenderModule {
    //     id: render2
    //     x: 829
    //     y: 0
    //     width: parent.width * 0.35
    //     height: parent.height * 0.5
    //     sliceOrientation: Image2D.Coronal
    // }

    // RenderModule {
    //     id: render3
    //     x: 0
    //     y: 546
    //     width: parent.width * 0.35
    //     height: parent.height * 0.5
    //     sliceOrientation: Image2D.Sagittal
    // }

    // Item{
    //     id: renderModule1
    //     x: 0
    //     y: 0
    //     z: 1
    //     width:parent.width*0.784
    //     height:parent.height*1

    //     VTKRenderWindow {
    //         z: 1
    //         id: vtkwindow
    //         width: parent.width
    //         height: parent.height
    //         anchors.centerIn: parent
    //     }

    //     Image2D {
    //         id: image2d1
    //         x: parent.width * 0.05     
    //         y: parent.height * 0.05
    //         width: parent.width*0.4
    //         height: parent.height*0.4
    //         renderWindow: vtkwindow
    //         autoResetCamera: true
    //         opacity: 0.7
    //         sliceOrientation: Image2D.Axial

       

    //     }
    //      Image2D {
    //         id: image2d2
    //         x: parent.width * 0.5     
    //         y: parent.height * 0.05
    //         width: parent.width*0.4
    //         height: parent.height*0.4
    //         renderWindow: vtkwindow
    //         autoResetCamera: true
    //         opacity: 0.7
    //         sliceOrientation: Image2D.Sagittal
    //     }
    //     Image2D {
    //         id: image2d3
    //         x: parent.width * 0.05     
    //         y: parent.height * 0.5
    //         width: parent.width*0.4
    //         height: parent.height*0.4
    //         renderWindow: vtkwindow
    //         autoResetCamera: true
    //         opacity: 0.7
    //         sliceOrientation: Image2D.Coronal
    //     }


    //     } 



    // }




    RenderModule {
        id: render3
        x: 0
        y: 0
        width: parent.width * 0.784
        height: parent.height * 1
       // sliceOrientation: Image2D.Axial
    }




    
    
  
    
}

