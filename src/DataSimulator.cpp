#include "DataSimulator.h"

DataSimulator::DataSimulator(QObject *parent) : QObject(parent), _counter(0) {
  connect(&_timer, &QTimer::timeout, this, &DataSimulator::generateData);

  _timer.start(1000);
}

void DataSimulator::generateData() {
  VitalSigns v;

  // -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- -- --- -- --
  // Change scenario
  // every 10
  // seconds
  //---------------------------------------

  int scenario = (_counter / 10) % 5;

  switch (scenario) {
    //--------------------------------------
    // 0 - Normal Patient
    //--------------------------------------

  case 0:

    v.heartRate = 78;
    v.spo2 = 98;
    v.systolicBP = 120;
    v.diastolicBP = 80;
    v.temperature = 37.0;

    break;

    //---------------------------------------
    // 1 - Fever + tachycardia
    //---------------------------------------

  case 1:

    v.heartRate = 115;
    v.spo2 = 97;
    v.systolicBP = 128;
    v.diastolicBP = 82;
    v.temperature = 39.4;

    break;

    //---------------------------------------
    // 2 - Low Oxygen + High HR
    //---------------------------------------

  case 2:

    v.heartRate = 125;
    v.spo2 = 87;
    v.systolicBP = 25;
    v.diastolicBP = 80;
    v.temperature = 37.2;

    break;

    //---------------------------------------
    // 3 - High BP + Fever
    //---------------------------------------

  case 3:

    v.heartRate = 105;
    v.spo2 = 96;
    v.systolicBP = 165;
    v.diastolicBP = 102;
    v.temperature = 38.9;

    break;

    //--------------------------------------
    // 4 - Critical Patient
    //--------------------------------------

  case 4:

    v.heartRate = 140;
    v.spo2 = 82;
    v.systolicBP = 190;
    v.diastolicBP = 125;
    v.temperature = 40.6;

    break;
  }
  v.timestamp = QDateTime::currentDateTime();
  emit dataUpdated(v);

  _counter++;

  if (_counter >= 50) {
    _counter = 0;
  }
}
