#ifndef DATASIMULATOR_H
#define DATASIMULATOR_H

#include <QObject>
#include <QTimer>

#include "VitalSigns.h"

class DataSimulator : public QObject {
  Q_OBJECT

public:
  explicit DataSimulator(QObject *parent = nullptr);

signals:
  void dataUpdated(VitalSigns data);

private slots:
  void generateData();

private:
  QTimer _timer;
  int _counter;
};

#endif // DATASIMULATOR_H
