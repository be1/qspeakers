#ifndef UNDOCOMMANDS_H
#define UNDOCOMMANDS_H

#include <QUndoCommand>
#include "mainwindow.h"

class GenericCommand: public QUndoCommand
{
public:
    GenericCommand(QObject *parent = nullptr)
        : mainwindow(static_cast<MainWindow*>(parent)) {}

    void redo() override {
        qDebug() << "set projectSaved to false";
        this->mainwindow->projectSaved = false;
    }

protected:
    MainWindow* mainwindow;
};

template <typename T>

class TypedCommand: public GenericCommand
{
public:
    TypedCommand(T older, T newer, QObject* parent)
        : GenericCommand(parent) {
        this->older = older;
        this->newer = newer;
    }

    void undo() override {
        qDebug() << "undo to" << older;
        GenericCommand::undo();
    }

    void redo() override {
        qDebug() << "redo to" << newer;
        GenericCommand::redo();
    }

protected:
    T older;
    T newer;
};

class NumberCommand: public TypedCommand<int>
{
public:
    NumberCommand(int older, int newer, QObject *parent)
        : TypedCommand<int>(older, newer, parent) {
    }

    void undo() override {
        this->mainwindow->changeSpeakerNumber(older);
        TypedCommand<int>::undo();
    }

    void redo() override {
        this->mainwindow->changeSpeakerNumber(newer);
        TypedCommand<int>::redo();
    }
};

class VendorCommand: public TypedCommand<QString>
{
public:
    VendorCommand(const QString& older, const QString& newer, const Speaker& oldspeaker, QObject *parent)
        : TypedCommand<QString>(older, newer, parent) {
      this->oldspeaker = oldspeaker;
    }

    void undo() override {
        this->mainwindow->changeVendor(older, oldspeaker);
        TypedCommand<QString>::undo();
    }

    void redo() override {
        this->mainwindow->changeVendor(newer, Speaker());
        TypedCommand<QString>::redo();
    }

private:
    Speaker oldspeaker;
};

class ModelCommand: public TypedCommand<QString>
{
public:
    ModelCommand(const QString& older, const QString& newer, QObject *parent)
        : TypedCommand<QString>(older, newer, parent) {
    }

    void undo() override {
        this->mainwindow->changeModel(older);
        TypedCommand<QString>::undo();
    }

    void redo() override {
        this->mainwindow->changeModel(newer);
        TypedCommand<QString>::redo();
    }
};

class SealedVolumeCommand: public TypedCommand<double>
{
public:
    SealedVolumeCommand(double older, double newer, QObject *parent)
        : TypedCommand<double>(older, newer, parent) {
    }

    void undo() override {
        this->mainwindow->changeSealedVolume(older);
        TypedCommand<double>::undo();
    }

    void redo() override {
        this->mainwindow->changeSealedVolume(newer);
        TypedCommand<double>::redo();
    }
};

class PortedVolumeCommand: public TypedCommand<double>
{
public:
    PortedVolumeCommand(double older, double newer, QObject *parent)
        : TypedCommand<double>(older, newer, parent) {
    }

    void undo() override {
        this->mainwindow->changePortedVolume(older);
        TypedCommand<double>::undo();
    }

    void redo() override {
        this->mainwindow->changePortedVolume(newer);
        TypedCommand<double>::redo();
    }
};

class PortedResFreqCommand: public TypedCommand<double>
{
public:
    PortedResFreqCommand(double older, double newer, QObject *parent)
        : TypedCommand<double>(older, newer, parent) {
    }

    void undo() override {
        this->mainwindow->changePortedResFreq(older);
        TypedCommand<double>::undo();
    }

    void redo() override {
        this->mainwindow->changePortedResFreq(newer);
        TypedCommand<double>::redo();
    }
};

class PortedPortNumberCommand: public TypedCommand<unsigned int>
{
public:
    PortedPortNumberCommand(unsigned int older, unsigned int newer, QObject *parent)
        : TypedCommand<unsigned int>(older, newer, parent) {
    }

    void undo() override {
        this->mainwindow->changePortedPortNumber(older);
        TypedCommand<unsigned int>::undo();
    }

    void redo() override {
        this->mainwindow->changePortedPortNumber(newer);
        TypedCommand<unsigned int>::redo();
    }
};

class PortedPortDiamCommand: public TypedCommand<double>
{
public:
    PortedPortDiamCommand(double older, double newer, QObject *parent)
        : TypedCommand<double>(older, newer, parent) {
    }

    void undo() override {
        this->mainwindow->changePortedPortDiam(older);
        TypedCommand<double>::undo();
    }

    void redo() override {
        this->mainwindow->changePortedPortDiam(newer);
        TypedCommand<double>::redo();
    }
};

class PortedSlotPortCommand: public TypedCommand<bool>
{
public:
    PortedSlotPortCommand(bool older, bool newer, QObject *parent)
        : TypedCommand<bool>(older, newer, parent) {
    }

    void undo() override {
        this->mainwindow->changePortedSlotPortActivation(older);
        TypedCommand<bool>::undo();
    }

    void redo() override {
        this->mainwindow->changePortedSlotPortActivation(newer);
        TypedCommand<bool>::redo();
    }
};

class PortedSlotWidthCommand: public TypedCommand<double>
{
public:
    PortedSlotWidthCommand(double older, double newer, QObject *parent)
        : TypedCommand<double>(older, newer, parent) {
    }

    void undo() override {
        this->mainwindow->changePortedSlotWidth(older);
        TypedCommand<double>::undo();
    }

    void redo() override {
        this->mainwindow->changePortedSlotWidth(newer);
        TypedCommand<double>::redo();
    }
};

class BPSealedVolumeCommand: public TypedCommand<double>
{
public:
    BPSealedVolumeCommand(double older, double newer, QObject *parent)
        : TypedCommand<double>(older, newer, parent) {
    }

    void undo() override {
        this->mainwindow->changeBPSealedVolume(this->older);
        TypedCommand<double>::undo();
    }

    void redo() override {
        this->mainwindow->changeBPSealedVolume(this->newer);
        TypedCommand<double>::redo();
    }
};

class BPPortedVolumeCommand: public TypedCommand<double>
{
public:
    BPPortedVolumeCommand(double older, double newer, QObject *parent)
        : TypedCommand<double>(older, newer, parent) {
    }

    void undo() override {
        this->mainwindow->changeBPPortedVolume(older);
        TypedCommand<double>::undo();
    }

    void redo() override {
        this->mainwindow->changeBPPortedVolume(newer);
        TypedCommand<double>::redo();
    }
};

class BPPortedResFreqCommand: public TypedCommand<double>
{
public:
    BPPortedResFreqCommand(double older, double newer, QObject *parent)
        : TypedCommand<double>(older, newer, parent) {
    }

    void undo() override {
        this->mainwindow->changeBPPortedResFreq(older);
        TypedCommand<double>::undo();
    }

    void redo() override {
        this->mainwindow->changeBPPortedResFreq(newer);
        TypedCommand<double>::redo();
    }
};

class BPPortedPortNumberCommand: public TypedCommand<unsigned int>
{
public:
    BPPortedPortNumberCommand(unsigned int older, unsigned int newer, QObject *parent)
        : TypedCommand<unsigned int>(older, newer, parent) {
    }

    void undo() override {
        this->mainwindow->changeBPPortedPortNumber(older);
        TypedCommand<unsigned int>::undo();
    }

    void redo() override {
        this->mainwindow->changeBPPortedPortNumber(newer);
        TypedCommand<unsigned int>::redo();
    }
};

class BPPortedPortDiamCommand: public TypedCommand<double>
{
public:
    BPPortedPortDiamCommand(double older, double newer, QObject *parent)
        : TypedCommand<double>(older, newer, parent) {
    }

    void undo() override {
        this->mainwindow->changeBPPortedPortDiam(older);
        TypedCommand<double>::undo();
    }

    void redo() override {
        this->mainwindow->changeBPPortedPortDiam(newer);
        TypedCommand<double>::redo();
    }
};

class BPPortedSlotPortCommand: public TypedCommand<bool>
{
public:
    BPPortedSlotPortCommand(bool older, bool newer, QObject* parent)
        : TypedCommand<bool>(older, newer, parent) {
    }

    void undo() override {
        this->mainwindow->changeBPPortedSlotPortActivation(older);
        TypedCommand<bool>::undo();
    }

    void redo() override {
        this->mainwindow->changeBPPortedSlotPortActivation(newer);
        TypedCommand<bool>::redo();
    }
};

class BPPortedSlotWidthCommand: public TypedCommand<double>
{
public:
    BPPortedSlotWidthCommand(double older, double newer, QObject* parent)
        : TypedCommand<double>(older, newer, parent) {
    }

    void undo() override {
        this->mainwindow->changeBPPortedSlotWidth(older);
        TypedCommand<double>::undo();
    }

    void redo() override {
        this->mainwindow->changeBPPortedSlotWidth(newer);
        TypedCommand<double>::redo();
    }
};

class PortedQualityCommand: public TypedCommand<int>
{
public:
    PortedQualityCommand(int older, int newer, QObject *parent)
        : TypedCommand<int>(older, newer, parent) {
    }

    void undo() override {
        this->mainwindow->changePortedQualityLossFactor(older);
        TypedCommand<int>::undo();
    }

    void redo() override {
        this->mainwindow->changePortedQualityLossFactor(newer);
        TypedCommand<int>::redo();
    }
};

class BPQualityCommand: public TypedCommand<int>
{
public:
    BPQualityCommand(int older, int newer, QObject *parent)
        : TypedCommand<int>(older, newer, parent) {
    }

    void undo() override {
        this->mainwindow->changeBPQualityLossFactor(older);
        TypedCommand<int>::undo();
    }

    void redo() override {
        this->mainwindow->changeBPQualityLossFactor(newer);
        TypedCommand<int>::redo();
    }
};

#endif // UNDOCOMMANDS_H
