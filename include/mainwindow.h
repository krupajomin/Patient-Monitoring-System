#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include "widgets/vitalcard.h"
#include <DataSimulator.h>
#include <QElapsedTimer>
#include <QHBoxLayout>
#include <QLabel>
#include <QMainWindow>
#include <QProgressBar>
#include <QPushButton>
#include <VitalSigns.h>
#include <ecgwidget.h>

class MainWindow : public QMainWindow {
  Q_OBJECT

public:
  explicit MainWindow(QWidget *parent = nullptr);

private slots:
  void updateData(VitalSigns data);
  void startCapture();
  void stopCapture();
  void blinkRecordingIndicator();
  void updateRecordingDuration();
  void updateAlarmBlinking();

private:
  VitalCard *_hrCard;
  VitalCard *_spo2Card;
  VitalCard *_bpCard;
  VitalCard *_tempCard;

  DataSimulator _simulator;
  QFrame *_ecgCard;
  EcgWidget *_ecgWidget;

  QFrame *_statusCard;
  QLabel *_statusText;

  QLabel *_timeLabel;

  QPushButton *_startCaptureButton;
  QPushButton *_stopCaptureButton;
  QLabel *_captureStatusLabel;
  QHBoxLayout *_captureLayout;
  bool _isCapturing;

  QFrame *_patientCard;
  QString _patientName;
  QString _patientId;

  QVector<VitalSigns> _capturedData;

  QTimer _recordingBlinkTimer;
  bool _blinkState;

  QTimer _alarmBlinkTimer;
  bool _alarmBlinkState;

  QElapsedTimer _recordingElapsedTimer;
  QTimer _recordingDurationTimer;

  QTimer _alarmBeepTimer;
  bool _criticalAlarmActive;

  void createVitalCards();
  void createEcgCard();
  void createCaptureControls();
  void setupConnections();
  void createStatusCard();
  void createPatientCard();
};

#endif
