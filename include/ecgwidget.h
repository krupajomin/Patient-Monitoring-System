#ifndef ECGWIDGET_H
#define ECGWIDGET_H

#include <QTimer>
#include <QVector>
#include <QWidget>

class EcgWidget : public QWidget {
  Q_OBJECT

public:
  explicit EcgWidget(QWidget *parent = nullptr);

  void setHeartRate(int hr);

protected:
  void paintEvent(QPaintEvent *event) override;

private slots:
  void updateWave();

private:
  enum EcgSegment { Baseline, PWave, QWave, RWave, SWave, TWave };

  QVector<int> _points;
  QVector<EcgSegment> _segments;

  QTimer _timer;

  int _x;
  int _heartRate;
  int _sweepX;
};

#endif
