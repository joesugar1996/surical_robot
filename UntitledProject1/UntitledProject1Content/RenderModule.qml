// RenderModule.qml (programmatic layout)
import QtQuick
import QtQuick.Controls
import VTK 9.4
import com.company.Image2D 1.0
import com.company.signalSlotManager 1.0

Item {
    id: renderModule
    x: 0
    y: 0
    z: 1
    width: 800; height: 900

    property int sliceOrientation: 0
    property real gap: 9
    property real topH: height * 0.45
    property real halfW: (width - gap) / 2
    property real botH: height - topH - gap

    VTKRenderWindow { id: vtkwindow; anchors.fill: parent }

    Image2D {
        id: axial
        renderWindow: vtkwindow
        autoResetCamera: true
        opacity: 0.9
        
    }
    Image2D {
        id: sagittal
        renderWindow: vtkwindow
        autoResetCamera: true
        opacity: 0.9

    }
    Image2D {
        id: coronal
        renderWindow: vtkwindow
        autoResetCamera: true
        opacity: 0.9
        
    }

    Slider {
        id: axialSliderSliceIndex
        z:1
        from: SignalSlotManager.axialSliceMin
        to: SignalSlotManager.axialSliceMax
        stepSize: 1
        onValueChanged: {
            SignalSlotManager.axialSlice = value
        }
    }

    Slider {
        id: sagittalSliderSliceIndex
        z:1
        from: SignalSlotManager.sagittalSliceMin
        to: SignalSlotManager.sagittalSliceMax
        stepSize: 1
        onValueChanged: {
            SignalSlotManager.sagittalSlice = value
        }
    }

    Slider {
        id: coronalSliderSliceIndex
        z:1
        from: SignalSlotManager.coronalSliceMin
        to: SignalSlotManager.coronalSliceMax
        stepSize: 1
        onValueChanged: {
            SignalSlotManager.coronalSlice = value
        }
    }
    // call this whenever we need to recompute positions
    function updateLayout() {
        // default layout: top two + bottom full

        axialSliderSliceIndex.x = 0
        axialSliderSliceIndex.y = 0
        axialSliderSliceIndex.width = halfW;
        axialSliderSliceIndex.height = 30;

        axial.x = 0; 
        axial.y = 0; 
        axial.width = halfW; 
        axial.height = topH;
        axial.sliceOrientation = Image2D.Axial;


        sagittalSliderSliceIndex.x = halfW + gap
        sagittalSliderSliceIndex.y = 0
        sagittalSliderSliceIndex.width = halfW;
        sagittalSliderSliceIndex.height = 30;

        sagittal.x = halfW + gap; 
        sagittal.y = 0; 
        sagittal.width = halfW; 
        sagittal.height = topH;
        sagittal.sliceOrientation = Image2D.Sagittal;
        

        coronalSliderSliceIndex.x = 0   
        coronalSliderSliceIndex.y = topH + gap 
        coronalSliderSliceIndex.width = halfW;
        coronalSliderSliceIndex.height = 30;   

        coronal.x = 0; 
        coronal.y = topH + gap; 
        coronal.width = halfW; 
        coronal.height = botH;
        coronal.sliceOrientation = Image2D.Coronal;


        // override by orientation if needed
        switch (sliceOrientation) {
        case Image2D.Axial:
            // maybe make axial larger/center
            axial.width = width * 0.6; axial.height = height; axial.x = 0; axial.y = 0
            axialSliderSliceIndex.x = 0; axialSliderSliceIndex.y = 0;axialSliderSliceIndex.width = width * 0.6
           // sagittal.visible = true; coronal.visible = true
            break;
        case Image2D.Coronal:
            // make coronal prominent
          //  axial.visible = true; sagittal.visible = true; coronal.visible = true
            coronal.width = width * 0.6; coronal.height = height; coronal.x = 0; coronal.y = 0
            coronalSliderSliceIndex.x = 0; coronalSliderSliceIndex.y = 0;coronalSliderSliceIndex.width = width * 0.6
            break;
        case Image2D.Sagittal:
            // sagittal prominent
            sagittal.width = width * 0.6; sagittal.height = height; sagittal.x = 0; sagittal.y = 0
            sagittalSliderSliceIndex.x = 0; sagittalSliderSliceIndex.y = 0;sagittalSliderSliceIndex.width = width * 0.6
            break;
        }
    }

    // keep layout in sync with size & orientation changes
    onWidthChanged: updateLayout()
    onHeightChanged: updateLayout()
    onSliceOrientationChanged: {
        console.log("RenderModule: sliceOrientation changed to", sliceOrientation)
        updateLayout()
    }

    Component.onCompleted: updateLayout()
}
