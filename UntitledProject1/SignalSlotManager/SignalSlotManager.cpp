// SignalSlotManager.cpp
#include "SignalSlotManager.h"
#include "ImageDataManager.h"
#include <QUrl>


SignalSlotManager* SignalSlotManager::s_instance = nullptr;

SignalSlotManager::SignalSlotManager(QObject *parent)
    : QObject(parent) {
}


SignalSlotManager* SignalSlotManager::instance() {
    if (! s_instance) {
        s_instance = new SignalSlotManager();
    }
    return s_instance;
}


void SignalSlotManager::processCommand(const QString &type, const QString &boundary, const QString &operation) {

    qDebug() << "type" << type;
    qDebug() << "boundary" << boundary;
    qDebug() << "operation" << operation;
  
}


QString SignalSlotManager::x() {
    return m_x;
}


double SignalSlotManager::scalerShift() { 
    return m_scalerShift; 
}


void SignalSlotManager::setX(QString val) {
    qDebug() << "get x:" << val;
    m_x = val;
    emit xChanged();
}


void SignalSlotManager::set_scalerShift(double shift) {
    if (qFuzzyCompare(m_scalerShift + 1.0, shift + 1.0)) return; // avoid noisy signals
    m_scalerShift = shift;
    emit scalerShiftChanged();               // QML bindings
    emit scalerShiftValueChanged(m_scalerShift);  // C++ listeners (passes value)
}


bool SignalSlotManager::loadDICOM(const QString& folderUrlOrPath) {
  // 支援 "file:///C:/DICOM" 或 "C:/DICOM"
  QUrl u(folderUrlOrPath);
  const QString local = u.isLocalFile() ? u.toLocalFile() : folderUrlOrPath;

  const bool ok = ImageDataManager::instance().loadDICOM(local);
  if (ok) emit volumeLoaded();  // 通知 QML/視圖去刷新
  return ok;
}

//////////SLICE///////////

//axial//
void SignalSlotManager::setAxialSlice(int v) {
    if (v == m_axialSlice) return;
    m_axialSlice = v;
    emit axialSliceChanged(v);
}
void SignalSlotManager::setAxialSliceMin(int v) {
    if (v == m_axialMin) return;
    m_axialMin = v;
    emit axialSliceRangeChanged(m_axialMin, m_axialMax);
}
void SignalSlotManager::setAxialSliceMax(int v) {
    if (v == m_axialMax) return;
    m_axialMax = v;
    emit axialSliceRangeChanged(m_axialMin, m_axialMax);
}

//coronal//
void SignalSlotManager::setCoronalSlice(int v) {
    if (v == m_coronalSlice) return;
    m_coronalSlice = v;
    emit coronalSliceChanged(v);
}
void SignalSlotManager::setCoronalSliceMin(int v) {
    if (v == m_coronalMin) return;
    m_coronalMin = v;
    emit coronalSliceRangeChanged(m_coronalMin, m_coronalMax);
}
void SignalSlotManager::setCoronalSliceMax(int v) {
    if (v == m_coronalMax) return;
    m_coronalMax = v;
    emit coronalSliceRangeChanged(m_coronalMin, m_coronalMax);
}

//sagittal//
void SignalSlotManager::setSagittalSlice(int v) {
    if (v == m_sagittalSlice) return;
    m_sagittalSlice = v;
    emit sagittalSliceChanged(v);
}
void SignalSlotManager::setSagittalSliceMin(int v) {
    if (v == m_sagittalMin) return;
    m_sagittalMin = v;
    emit sagittalSliceRangeChanged(m_sagittalMin, m_sagittalMax);
}
void SignalSlotManager::setSagittalSliceMax(int v) {
    if (v == m_sagittalMax) return;
    m_sagittalMax = v;
    emit sagittalSliceRangeChanged(m_sagittalMin, m_sagittalMax);
}

