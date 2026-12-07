#ifndef VITALSIGNS_H
#define VITALSIGNS_H

#include <QDateTime>


struct VitalSigns {
  QDateTime timestamp;
  int heartRate;
  int spo2;
  int systolicBP;
  int diastolicBP;
  double temperature;
};

#endif
