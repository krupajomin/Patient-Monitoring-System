#include "widgets/vitalcard.h"

#include <QLabel>
#include <QProgressBar>
#include <QVBoxLayout>

VitalCard::VitalCard(const QString &title, const QString &valueColor,
                     QWidget *parent)
    : QFrame(parent) {
  setStyleSheet("background:#1E1E1E;"
                "border:1px solid #333;"
                "border-radius:12px;");

  _title = new QLabel(title);

  _value = new QLabel("--");

  _status = new QLabel("✅ NORMAL");

  _bar = new QProgressBar();

  _normalStateColor = QString("#FFD54F");

  _title->setStyleSheet("font-size:14px;"
                        "font-weight:bold;"
                        "color:#AAAAAA;");

  _value->setStyleSheet(QString("font-size:42px;"
                                "font-weight:bold;"
                                "color:%1;")
                            .arg(valueColor));

  auto *layout = new QVBoxLayout(this);

  layout->addWidget(_title);
  layout->addWidget(_value);
  layout->addWidget(_status);
  layout->addWidget(_bar);
}

void VitalCard::setValue(const QString &value) { _value->setText(value); }

void VitalCard::setStatus(const QString &text, const QString &color) {
  _status->setText(text);

  _status->setStyleSheet(QString("font-size:14px;"
                                 "font-weight:bold;"
                                 "color:%1;")
                             .arg(color));
}

void VitalCard::setRange(int min, int max) { _bar->setRange(min, max); }

void VitalCard::setProgressValue(int value) { _bar->setValue(value); }
void VitalCard::setCriticalAlarm(bool enabled) {
  _criticalAlarm = enabled;

  if (!enabled) {
    _value->setStyleSheet(QString("font-size:42px;"
                                  "font-weight:bold;"
                                  "color:%1;")
                              .arg(_normalStateColor));
  }
}

void VitalCard::setBlinkState(bool state) {
  if (!_criticalAlarm)
    return;

  if (state) {
    _value->setStyleSheet("font-size:42px;"
                          "font-weight:bold;"
                          "color:#FF0000;");
  } else {
    _value->setStyleSheet("font-size:42px;"
                          "font-weight:bold;"
                          "color:#222222;");
  }
}
