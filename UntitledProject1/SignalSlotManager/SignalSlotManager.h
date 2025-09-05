// SignalSlotManager.h
#pragma once
#include <QString>
#include <QList>
#include <QObject> 
#include <QDebug>
#include <QtQml>

class SignalSlotManager : public QObject 
{
    Q_OBJECT
    QML_ELEMENT

    Q_PROPERTY(QString x READ x WRITE setX  NOTIFY xChanged)
    Q_PROPERTY(bool syncMode READ syncMode WRITE setSyncMode NOTIFY syncModeChanged)
    Q_PROPERTY(double scalerShift READ scalerShift WRITE set_scalerShift  NOTIFY scalerShiftChanged)

    //////////SLICE///////////

    //axial//
    Q_PROPERTY(int axialSlice READ axialSlice WRITE setAxialSlice NOTIFY axialSliceChanged)
    Q_PROPERTY(int axialSliceMin READ axialSliceMin WRITE setAxialSliceMin NOTIFY axialSliceRangeChanged)
    Q_PROPERTY(int axialSliceMax READ axialSliceMax WRITE setAxialSliceMax NOTIFY axialSliceRangeChanged)

    //coronal//
    Q_PROPERTY(int coronalSlice READ coronalSlice WRITE setCoronalSlice NOTIFY coronalSliceChanged)
    Q_PROPERTY(int coronalSliceMin READ coronalSliceMin WRITE setCoronalSliceMin NOTIFY coronalSliceRangeChanged)
    Q_PROPERTY(int coronalSliceMax READ coronalSliceMax WRITE setCoronalSliceMax NOTIFY coronalSliceRangeChanged)
 
    //sagittal//
    Q_PROPERTY(int sagittalSlice READ sagittalSlice WRITE setSagittalSlice NOTIFY sagittalSliceChanged)
    Q_PROPERTY(int sagittalSliceMin READ sagittalSliceMin WRITE setSagittalSliceMin NOTIFY sagittalSliceRangeChanged)
    Q_PROPERTY(int sagittalSliceMax READ sagittalSliceMax WRITE setSagittalSliceMax NOTIFY sagittalSliceRangeChanged)

    
    //////////SLICE///////////


public:
    explicit SignalSlotManager(QObject *parent = nullptr);
    static SignalSlotManager* instance();

    QString x();   
    void setX(QString val);


    double  scalerShift();
    void set_scalerShift(double shift);

    bool syncMode() const { return m_syncMode; }
    void setSyncMode(bool v) {
        if (m_syncMode != v) { m_syncMode = v; emit syncModeChanged(); }
    }

    Q_INVOKABLE bool loadDICOM(const QString& folderUrlOrPath);
    Q_INVOKABLE void updateCrosshair(double x, double y, double z) {
        if (m_syncMode) emit crosshairChanged(x, y, z);
    }

    //////////SLICE///////////

    // getters//
    int axialSlice() const{ return m_axialSlice; };
    int axialSliceMin() const{ return m_axialMin; };
    int axialSliceMax() const{ return m_axialMax; };
    int coronalSlice() const{ return m_coronalSlice; };
    int coronalSliceMin() const{ return m_coronalMin; };
    int coronalSliceMax() const{ return m_coronalMax; };
    int sagittalSlice() const{ return m_sagittalSlice; };
    int sagittalSliceMin() const{ return m_sagittalMin; };
    int sagittalSliceMax() const{ return m_sagittalMax; };

    //set//
    void setAxialSlice(int v);
    void setAxialSliceMin(int v);
    void setAxialSliceMax(int v);
  
    void setCoronalSlice(int v);
    void setCoronalSliceMin(int v);
    void setCoronalSliceMax(int v);

    void setSagittalSlice(int v);
    void setSagittalSliceMin(int v);
    void setSagittalSliceMax(int v);
    //////////SLICE///////////


signals:
    void xChanged();
    void scalerShiftChanged();
    void scalerShiftValueChanged(double); 
    void syncModeChanged();
    void crosshairChanged(double x, double y, double z);
    void volumeLoaded(); 
    //////////SLICE///////////

    void axialSliceChanged(int);
    void axialSliceRangeChanged(int min, int max);

    void coronalSliceChanged(int);
    void coronalSliceRangeChanged(int min, int max);

    void sagittalSliceChanged(int);
    void sagittalSliceRangeChanged(int min, int max);

    //////////SLICE///////////



public slots:
    void processCommand(const QString &type, const QString &boundary, const QString &operation);
    

private:
    //SignalSlotManager();
    static SignalSlotManager* s_instance;
    QString m_x = "hello";
    bool m_syncMode = false;
    double m_scalerShift = 0.0;

    //////////SLICE///////////
    int m_axialSlice = 0;
    int m_axialMin = 0, m_axialMax = 0;

    int m_coronalSlice = 0;
    int m_coronalMin = 0, m_coronalMax = 0;

    int m_sagittalSlice = 0;
    int m_sagittalMin = 0, m_sagittalMax = 0;

    //////////SLICE///////////
   

};