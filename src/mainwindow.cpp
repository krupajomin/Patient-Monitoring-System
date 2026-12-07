#include "mainwindow.h"

#include <QApplication>
#include <QFileDialog>
#include <QFrame>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QMessageBox>
#include <QProgressBar>
#include <QPushButton>
#include <QTextStream>
#include <QVBoxLayout>
#include <QWidget>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), _isCapturing(false), _blinkState(false),
      _alarmBlinkState(false), _criticalAlarmActive(false) {
  QWidget *centralWidget = new QWidget(this);

  setCentralWidget(centralWidget);

  resize(1100, 700);

  setWindowTitle("ICU Patient Monitoring System");
  _patientName = "John Smith";
  _patientId = "P10234";

  //---------------------------------
  // Dark Theme
  //---------------------------------

  setStyleSheet("QMainWindow { background-color: #121212; }"
                "QWidget { background-color: #121212; color:white; }");

  //---------------------------------
  // Header
  //---------------------------------

  QLabel *headerLabel = new QLabel("🏥 ICU PATIENT MONITORING SYSTEM");

  headerLabel->setAlignment(Qt::AlignCenter);

  headerLabel->setStyleSheet("color:#00E5FF;"
                             "font-size:26px;"
                             "font-weight:bold;"
                             "padding:10px;");

  //---------------------------------
  // Patient Information Card
  //---------------------------------
  createPatientCard();

  //---------------------------------
  // Fonts
  //---------------------------------
  QFont valueFont;
  valueFont.setPointSize(22);
  valueFont.setBold(true);

  //---------------------------------
  // Grid for Vitals
  //---------------------------------
  createVitalCards();
  QGridLayout *vitalsGrid = new QGridLayout();

  vitalsGrid->addWidget(_hrCard, 0, 0);
  vitalsGrid->addWidget(_spo2Card, 0, 1);
  vitalsGrid->addWidget(_bpCard, 1, 0);
  vitalsGrid->addWidget(_tempCard, 1, 1);

  //--------------------------------
  // ECG Card
  //---------------------------------
  createEcgCard();

  //---------------------------------
  // Capture Controls
  //---------------------------------
  createCaptureControls();

  //---------------------------------
  // Status Card
  //---------------------------------
  createStatusCard();

  //---------------------------------
  // Main Layout
  //---------------------------------

  QVBoxLayout *mainLayout = new QVBoxLayout(centralWidget);

  mainLayout->setSpacing(15);

  mainLayout->addWidget(headerLabel);
  mainLayout->addWidget(_patientCard);
  mainLayout->addLayout(vitalsGrid);
  mainLayout->addWidget(_ecgCard);
  mainLayout->addLayout(_captureLayout);
  mainLayout->addWidget(_statusCard);

  //---------------------------------
  // Connections
  //---------------------------------
  setupConnections();
}

void MainWindow::setupConnections() {
  connect(_startCaptureButton, &QPushButton::clicked, this,
          &MainWindow::startCapture);

  connect(_stopCaptureButton, &QPushButton::clicked, this,
          &MainWindow::stopCapture);

  connect(&_recordingBlinkTimer, &QTimer::timeout, this,
          &MainWindow::blinkRecordingIndicator);

  connect(&_recordingDurationTimer, &QTimer::timeout, this,
          &MainWindow::updateRecordingDuration);

  connect(&_simulator, &DataSimulator::dataUpdated, this,
          &MainWindow::updateData);

  connect(&_alarmBlinkTimer, &QTimer::timeout, this,
          &MainWindow::updateAlarmBlinking);

  _alarmBlinkTimer.start(500);

  connect(&_alarmBeepTimer, &QTimer::timeout, this, &QApplication::beep);
}

void MainWindow::createCaptureControls() {
  _startCaptureButton = new QPushButton("▶ Start Capture");

  _stopCaptureButton = new QPushButton("■ Stop Capture");

  _startCaptureButton->setStyleSheet("background:#00AA55;"
                                     "color:white;"
                                     "font-weight:bold;"
                                     "padding:8px;");

  _stopCaptureButton->setStyleSheet("background:#CC3333;"
                                    "color:white;"
                                    "font-weight:bold;"
                                    "padding:8px;");

  _captureStatusLabel = new QLabel("🔴 RECORDING");

  _captureStatusLabel->setAlignment(Qt::AlignCenter);

  _captureStatusLabel->setStyleSheet("font-size:16px;"
                                     "font-weight:bold;"
                                     "color:#FF5252;");

  _captureStatusLabel->hide();

  _captureLayout = new QHBoxLayout();

  _captureLayout->addWidget(_startCaptureButton);

  _captureLayout->addWidget(_stopCaptureButton);

  _captureLayout->addWidget(_captureStatusLabel);
}

void MainWindow::createPatientCard() {
  _patientCard = new QFrame();

  _patientCard->setStyleSheet("QFrame {"
                              "background:#1E1E1E;"
                              "border:1px solid #333;"
                              "border-radius:12px;"
                              "padding:10px;"
                              "}");

  QLabel *patientName = new QLabel(QString("👤 Patient : %1").arg(_patientName));

  QLabel *patientAge = new QLabel("🎂 Age : 45 Years");

  QLabel *patientGender = new QLabel("🚻 Gender : Male");

  QLabel *patientId = new QLabel(QString("🆔 Patient ID : %1").arg(_patientId));

  QLabel *patientBed = new QLabel("🛏️ Bed : ICU-01");

  QString patientStyle = "font-size:14px;"
                         "font-weight:bold;"
                         "color:#E0E0E0;";

  patientName->setStyleSheet(patientStyle);
  patientAge->setStyleSheet(patientStyle);
  patientGender->setStyleSheet(patientStyle);
  patientId->setStyleSheet(patientStyle);
  patientBed->setStyleSheet(patientStyle);

  _timeLabel = new QLabel("🕒 Time : --");
  _timeLabel->setStyleSheet(patientStyle);

  QHBoxLayout *patientLayout = new QHBoxLayout(_patientCard);

  patientLayout->addWidget(patientName);
  patientLayout->addStretch();

  patientLayout->addWidget(patientAge);
  patientLayout->addStretch();

  patientLayout->addWidget(patientGender);
  patientLayout->addStretch();

  patientLayout->addWidget(patientId);
  patientLayout->addStretch();

  patientLayout->addWidget(patientBed);
  patientLayout->addStretch();

  patientLayout->addWidget(_timeLabel);
}

void MainWindow::createStatusCard() {
  _statusCard = new QFrame();

  _statusCard->setStyleSheet(_hrCard->styleSheet());

  _statusText = new QLabel("🟢 STATUS : NORMAL");

  _statusText->setAlignment(Qt::AlignCenter);

  _statusText->setStyleSheet("font-size:22px;"
                             "font-weight:bold;"
                             "color:#00E676;");

  QVBoxLayout *statusLayout = new QVBoxLayout(_statusCard);

  statusLayout->addWidget(_statusText);

  return;
}

void MainWindow::createEcgCard() {
  _ecgCard = new QFrame();

  _ecgCard->setStyleSheet("background:#1E1E1E;"
                          "border:1px solid #333;"
                          "border-radius:12px;");

  QLabel *ecgTitle = new QLabel("📈 ECG MONITOR");

  ecgTitle->setStyleSheet("font-size:18px;"
                          "font-weight:bold;"
                          "color:#00FF66;");

  _ecgWidget = new EcgWidget();

  QVBoxLayout *ecgLayout = new QVBoxLayout(_ecgCard);

  ecgLayout->addWidget(ecgTitle);
  ecgLayout->addWidget(_ecgWidget);
}

void MainWindow::updateData(VitalSigns data) {
  if (_isCapturing) {
    _capturedData.append(data);
  }

  _hrCard->setValue(QString("%1 BPM").arg(data.heartRate));
  _hrCard->setProgressValue(data.heartRate);
  _ecgWidget->setHeartRate(data.heartRate);

  _spo2Card->setValue(QString("%1 %").arg(data.spo2));
  _spo2Card->setProgressValue(data.spo2);

  _bpCard->setValue(
      QString("%1/%2 mmHg").arg(data.systolicBP).arg(data.diastolicBP));

  _tempCard->setValue(QString("%1 °C").arg(data.temperature, 0, 'f', 1));

  _timeLabel->setText(
      QString("🕒 %1").arg(data.timestamp.toString("dd-MMM-yyyy hh:mm:ss")));

  //________________________________
  // HR status
  //________________________________

  if (data.heartRate > 120) {
    _hrCard->setStatus("🚨 CRITICAL", "#FF5252");
  } else if (data.heartRate > 100 || data.heartRate < 60) {
    _hrCard->setStatus("⚠ HIGH", "#FFD54F");
  } else {
    _hrCard->setStatus("✅ NORMAL", "#00E676");
  }

  _hrCard->setCriticalAlarm(data.heartRate > 100 || data.heartRate < 60);

  //________________________________
  // SPO2 status
  //________________________________

  if (data.spo2 < 90) {
    _spo2Card->setStatus("🚨 CRITICAL", "#FF5252");
  } else if (data.spo2 < 95) {
    _spo2Card->setStatus("⚠ LOW", "#FFD54F");
  } else {
    _spo2Card->setStatus("✅ NORMAL", "#00E676");
  }
  _spo2Card->setCriticalAlarm(data.spo2 < 95);

  //________________________________
  // BP status
  //________________________________

  if (data.systolicBP >= 180 || data.diastolicBP >= 120) {
    _bpCard->setStatus("🚨 CRITICAL", "#FF5252");
  } else if (data.systolicBP >= 140 || data.diastolicBP >= 90) {
    _bpCard->setStatus("⚠ HIGH", "#FFD54F");
  } else {
    _bpCard->setStatus("✅ NORMAL", "#00E676");
  }

  _bpCard->setCriticalAlarm(data.systolicBP >= 140 || data.diastolicBP >= 90);

  //________________________________
  // TEMPERATURE status
  //________________________________
  if (data.temperature > 39.0) {
    _tempCard->setStatus("🔥 HIGH FEVER", "#FF5252");
  } else if (data.temperature > 37.5) {
    _tempCard->setStatus("⚠ FEVER", "#FFD54F");
  } else {
    _tempCard->setStatus("✅ NORMAL", "#00E676");
  }
  _tempCard->setCriticalAlarm(data.temperature > 39.0);
  //---------------------------------
  // Determine Overall Status
  //---------------------------------

  QString status;
  QString color;

  bool critical = (data.spo2 < 90) || (data.heartRate > 120) ||
                  (data.temperature > 39.0) || (data.systolicBP >= 180) ||
                  (data.diastolicBP >= 120) || (data.systolicBP < 70) ||
                  (data.diastolicBP < 40);

  bool warning = (data.spo2 < 95) || (data.heartRate < 60) ||
                 (data.heartRate > 100) || (data.temperature > 37.5) ||
                 (data.systolicBP >= 140) || (data.diastolicBP >= 90) ||
                 (data.systolicBP < 90) || (data.diastolicBP < 60);

  if (critical) {
    status = "🔴 CRITICAL";
    color = "#FF5252";
  } else if (warning) {
    status = "🟡 WARNING";
    color = "#FFD54F";
  } else {
    status = "🟢 NORMAL";
    color = "#00E676";
  }

  if (critical) {
    if (!_criticalAlarmActive) {
      _criticalAlarmActive = true;

      QApplication::beep(); // immediate beep

      if (!_alarmBeepTimer.isActive())
        _alarmBeepTimer.start(1000); // beep every 1 sec
    }
  } else {
    _criticalAlarmActive = false;

    _alarmBeepTimer.stop();
  }

  //---------------------------------
  // Detailed Status Message
  //---------------------------------

  QString details;

  //-----------------------------
  // Heart Rate
  //-----------------------------

  if (data.heartRate < 60)
    details += "❤️ HR: LOW | ";
  else if (data.heartRate > 120)
    details += "❤️ HR: CRITICAL | ";
  else if (data.heartRate > 100)
    details += "❤️ HR: HIGH | ";
  else
    details += "❤️ HR: NORMAL | ";

  //-----------------------------
  // SpO2
  //-----------------------------

  if (data.spo2 < 90)
    details += "🫁 O2: CRITICAL | ";
  else if (data.spo2 < 95)
    details += "🫁 O2: LOW | ";
  else
    details += "🫁 O2: NORMAL | ";

  //-----------------------------
  // Blood Pressure
  //-----------------------------

  if (data.systolicBP < 70 || data.diastolicBP < 40) {
    details += "🩸 BP: CRITICAL LOW | ";
  } else if (data.systolicBP < 90 || data.diastolicBP < 60) {
    details += "🩸 BP: LOW | ";
  } else if (data.systolicBP <= 120 && data.diastolicBP <= 80) {
    details += "🩸 BP: NORMAL | ";
  } else if (data.systolicBP < 140 && data.diastolicBP < 90) {
    details += "🩸 BP: ELEVATED | ";
  } else if (data.systolicBP < 180 && data.diastolicBP < 120) {
    details += "🩸 BP: HIGH | ";
  } else {
    details += "🩸 BP: CRITICAL | ";
  }

  //-----------------------------
  // Temperature
  //-----------------------------

  if (data.temperature < 35.0) {
    details += "🌡 TEMP: LOW";
  } else if (data.temperature > 39.0) {
    details += "🌡 TEMP: HIGH FEVER";
  } else if (data.temperature > 37.5) {
    details += "🌡 TEMP: FEVER";
  } else {
    details += "🌡 TEMP: NORMAL";
  }

  //---------------------------------
  // Update Status Card
  //---------------------------------

  _statusText->setText(status + "\n\n" + details);

  _statusText->setStyleSheet(QString("font-size:18px;"
                                     "font-weight:bold;"
                                     "padding:10px;"
                                     "color:%1;")
                                 .arg(color));
}

void MainWindow::createVitalCards() {
  _hrCard = new VitalCard("❤️ HEART RATE", "#FFD54F");
  _hrCard->setRange(40, 180);

  _spo2Card = new VitalCard("🫁 SPO2", "#FFD54F");
  _spo2Card->setRange(70, 100);

  _bpCard = new VitalCard("🩸 BLOOD PRESSURE", "#FFD54F");

  _tempCard = new VitalCard("🌡 TEMPERATURE", "#FFD54F");
}

void MainWindow::startCapture() {
  _capturedData.clear();

  _isCapturing = true;

  _blinkState = true;

  _recordingElapsedTimer.start();
  _recordingDurationTimer.start(1000);

  _captureStatusLabel->setText("🔴 RECORDING  00:00:00");

  _captureStatusLabel->show();

  _recordingBlinkTimer.start(500);
  updateRecordingDuration();

  QMessageBox::information(this, "Capture",
                           "Patient monitoring capture started.");
}

void MainWindow::stopCapture() {
  if (!_isCapturing) {
    QMessageBox::information(this, "Capture", "No active capture session.");
    return;
  }
  _recordingBlinkTimer.stop();
  _recordingDurationTimer.stop();
  _captureStatusLabel->hide();

  _isCapturing = false;

  QString defaultName =
      QString("%1_%2_%3.log")
          .arg(_patientName)
          .arg(_patientId)
          .arg(QDateTime::currentDateTime().toString("yyyyMMdd_hhmmss"));

  QString fileName = QFileDialog::getSaveFileName(
      this, "Save Monitoring Log", defaultName, "Log Files (*.log)");

  if (fileName.isEmpty()) {
    return;
  }

  QFile file(fileName);

  if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
    QMessageBox::critical(this, "Error", "Unable to save file.");
    return;
  }

  QTextStream out(&file);

  out << "PATIENT MONITORING SESSION\n";
  out << "=========================================================\n";

  out << "Patient Name : " << _patientName << "\n";

  out << "Patient ID   : " << _patientId << "\n";

  out << "Generated On : "
      << QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss") << "\n\n";

  out << "==================================================================="
         "=="
         "===============================\n";

  out << QString("%1").arg("Timestamp", -22) << QString("%1").arg("HR", -8)
      << QString("%1").arg("SpO2", -8) << QString("%1").arg("SYS", -8)
      << QString("%1").arg("DIA", -8) << QString("%1").arg("TEMP", -10)
      << "STATUS\n";

  out << "==================================================================="
         "=="
         "===============================\n";

  for (const VitalSigns &v : _capturedData) {
    QString status;

    bool critical = (v.spo2 < 90) || (v.heartRate > 120) ||
                    (v.temperature > 39.0) || (v.systolicBP >= 180) ||
                    (v.diastolicBP >= 120);

    bool warning = (v.spo2 < 95) || (v.heartRate < 60) || (v.heartRate > 100) ||
                   (v.temperature > 37.5) || (v.systolicBP >= 140) ||
                   (v.diastolicBP >= 90);

    if (critical)
      status = "CRITICAL";
    else if (warning)
      status = "WARNING";
    else
      status = "NORMAL";

    out << QString("%1").arg(v.timestamp.toString("yyyy-MM-dd hh:mm:ss"), -22)
        << QString("%1").arg(v.heartRate, -8) << QString("%1").arg(v.spo2, -8)
        << QString("%1").arg(v.systolicBP, -8)
        << QString("%1").arg(v.diastolicBP, -8)
        << QString("%1").arg(QString::number(v.temperature, 'f', 1), -10)
        << status << "\n";
  }

  file.close();

  QMessageBox::information(this, "Saved",
                           QString("Log saved:\n%1").arg(fileName));
}

void MainWindow::updateRecordingDuration() {
  qint64 elapsedSeconds = _recordingElapsedTimer.elapsed() / 1000;

  int hours = elapsedSeconds / 3600;

  int minutes = (elapsedSeconds % 3600) / 60;

  int seconds = elapsedSeconds % 60;

  QString duration = QString("%1:%2:%3")
                         .arg(hours, 2, 10, QChar('0'))
                         .arg(minutes, 2, 10, QChar('0'))
                         .arg(seconds, 2, 10, QChar('0'));

  _captureStatusLabel->setText(QString("🔴 RECORDING  %1").arg(duration));
}

void MainWindow::blinkRecordingIndicator() {
  if (!_isCapturing) {
    return;
  }

  _blinkState = !_blinkState;

  if (_blinkState) {
    _captureStatusLabel->setStyleSheet("font-size:16px;"
                                       "font-weight:bold;"
                                       "color:#FF5252;");
  } else {
    _captureStatusLabel->setStyleSheet("font-size:16px;"
                                       "font-weight:bold;"
                                       "color:#606060;");
  }
}

void MainWindow::updateAlarmBlinking() {
  _alarmBlinkState = !_alarmBlinkState;

  _hrCard->setBlinkState(_alarmBlinkState);
  _spo2Card->setBlinkState(_alarmBlinkState);
  _bpCard->setBlinkState(_alarmBlinkState);
  _tempCard->setBlinkState(_alarmBlinkState);
}
