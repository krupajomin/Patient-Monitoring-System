#include "ecgwidget.h"

#include <QPainter>
#include <QtMath>

EcgWidget::EcgWidget(QWidget *parent)
    : QWidget(parent), _x(0), _heartRate(75), _sweepX(0) {
  setMinimumHeight(220);

  connect(&_timer, &QTimer::timeout, this, &EcgWidget::updateWave);

  _timer.start(15);
}

void EcgWidget::setHeartRate(int hr) { _heartRate = qBound(30, hr, 220); }

void EcgWidget::updateWave() {
  int centerY = height() / 2;

  int beatLength = qBound(20, 5000 / _heartRate, 120);

  int pos = _x % beatLength;

  int y = centerY;

  EcgSegment segment = Baseline;

  //-------------------------------
  // P Wave
  //-------------------------------

  if (pos >= 5 && pos <= 9) {

    switch (pos) {
    case 5:
      y = centerY - 3;
      break;
    case 6:
      y = centerY - 7;
      break;
    case 7:
      y = centerY - 10;
      break;
    case 8:
      y = centerY - 7;
      break;
    case 9:
      y = centerY - 3;
      break;
    }

    segment = PWave;
  }
  //-------------------------------
  // Q Wave
  //-------------------------------
  else if (pos == 13) {
    y = centerY + 8;
    segment = QWave;
  }
  //-------------------------------
  // R Wave
  //-------------------------------
  else if (pos >= 14 && pos <= 16) {
    switch (pos) {
    case 14:
      y = centerY - 20;
      break;
    case 15:
      y = centerY - 70;
      break;
    case 16:
      y = centerY - 20;
      break;
    }
    segment = RWave;

  }
  //-------------------------------
  // S Wave
  //-------------------------------
  else if (pos == 17) {
    y = centerY + 15;
    segment = SWave;
  }

  //--------------------------------
  // T Wave
  //-------------------------------

  else if (pos >= 24 && pos <= 30) {
    switch (pos) {
    case 24:
      y = centerY - 4;
      break;
    case 25:
      y = centerY - 8;
      break;
    case 26:
      y = centerY - 12;
      break;
    case 27:
      y = centerY - 15;
      break;
    case 28:
      y = centerY - 12;
      break;
    case 29:
      y = centerY - 8;
      break;
    case 30:
      y = centerY - 4;
      break;
    }

    segment = TWave;
  }

  //--------------*-----------------
  // Baseline
  //-----------------------------*--

  else {
    y = centerY + static_cast<int>(qSin(_x * 0.10) * 2);
  }
  _points.append(y);
  _segments.append(segment);

  while (_points.size() > width()) {
    _points.removeFirst();
    _segments.removeFirst();
  }

  ++_x;

  ++_sweepX;

  if (_sweepX >= width()) {
    _sweepX = 0;
  }

  update();
}

void EcgWidget::paintEvent(QPaintEvent *event) {
  Q_UNUSED(event);
  QPainter painter(this);

  painter.setRenderHint(QPainter::Antialiasing, true);

  //--------------------------------
  // Background
  //-------------------------------

  painter.fillRect(rect(), Qt::black);

  //-------------------------------
  // ECG Grid
  //-------------------------------

  painter.setPen(QPen(QColor("#003300"), 1));

  for (int y = 0; y < height(); y += 20) {
    painter.drawLine(0, y, width(), y);
  }

  for (int x = 0; x < width(); x += 20) {
    painter.drawLine(x, 0, x, height());
  }

  //-------------------------------
  // Major Grid
  //-------------------------------

  painter.setPen(QPen(QColor("#006600"), 2));

  for (int y = 0; y < height(); y += 100) {
    painter.drawLine(0, y, width(), y);
  }

  for (int x = 0; x < width(); x += 100) {
    painter.drawLine(x, 0, x, height());
  }

  //-------------------------------
  // Draw ECG
  //-------------------------------

  int startX = width() - _points.size();

  for (int i = 1; i < _points.size(); ++i) {
    QColor color;

    switch (_segments[i]) {
    case PWave:
      color = QColor("#00BFFF"); // Blue
      break;

    case QWave:
      color = QColor("#FFA500"); // Orange
      break;

    case RWave:
      color = QColor("#FF0000"); // Red
      break;

    case SWave:
      color = QColor("#FFFF00"); // Yellow
      break;

    case TWave:
      color = QColor("#FF69B4"); // Pink
      break;

    default:
      color = QColor("#00FF00"); // Bright Green
      break;
    }

    // painter.setPen(QPen(color, 3));

    // painter.drawLine(i - 1, _points[i - 1], i, _points[i]);

    QColor fadeColor = color;

    int alpha = qBound(50, (i * 255) / _points.size(), 255);

    fadeColor.setAlpha(alpha);

    painter.setPen(QPen(fadeColor, 4));

    int x1 = startX + i - 1;
    int x2 = startX + i;

    if (x1 < 0 || x2 < 0) {
      continue;
    }

    painter.drawLine(x1, _points[i - 1], x2, _points[i]);
  }

  //--------------------------------
  // Sweep Glow
  //--------------------------------
  for (int glowWidth = 12; glowWidth >= 2; --glowWidth) {
    QColor glowColor("#00FF66");

    glowColor.setAlpha(glowWidth * 8);
    painter.setPen(QPen(glowColor, glowWidth));
    painter.drawLine(_sweepX, 0, _sweepX, height());
  }

  //--------------------------------
  // Main Sweep Line
  //--------------------------------

  painter.setPen(QPen(QColor("#00FF66"), 2));
  painter.drawLine(_sweepX, 0, _sweepX, height());

  //
  //-------------------------------
  // Legend
  //-------------------------------

  painter.setPen(Qt::white);
  painter.drawText(10, 20, QString("❤️ HR: %1 bpm").arg(_heartRate));

  int x = 220;
  int y = 15;

  // P
  painter.setBrush(QColor("#00BFFF"));
  painter.drawEllipse(x, y, 10, 10);
  painter.setPen(Qt::white);
  painter.drawText(x + 15, y + 10, "P");

  // Q
  x += 50;
  painter.setBrush(QColor("#FFA500"));
  painter.drawEllipse(x, y, 10, 10);
  painter.drawText(x + 15, y + 10, "Q");

  // R
  x += 50;
  painter.setBrush(QColor("#FF0000"));
  painter.drawEllipse(x, y, 10, 10);
  painter.drawText(x + 15, y + 10, "R");

  // S
  x += 50;
  painter.setBrush(QColor("#FFFF00"));
  painter.drawEllipse(x, y, 10, 10);
  painter.drawText(x + 15, y + 10, "S");

  // T
  x += 50;
  painter.setBrush(QColor("#FF69B4"));
  painter.drawEllipse(x, y, 10, 10);
  painter.drawText(x + 15, y + 10, "T");
}
