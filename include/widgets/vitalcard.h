#pragma once

#include <QFrame>
#include <QTimer>

class QLabel;
class QProgressBar;

class VitalCard : public QFrame {
  Q_OBJECT

public:
  explicit VitalCard(const QString &title, const QString &valueColor,
                     QWidget *parent = nullptr);

  void setValue(const QString &value);
  void setStatus(const QString &text, const QString &color);

  void setRange(int min, int max);
  void setProgressValue(int value);

  void setCriticalAlarm(bool enabled);
  void setBlinkState(bool state);

private:
  QLabel *_title;
  QLabel *_value;
  QLabel *_status;
  QProgressBar *_bar;
  bool _criticalAlarm = false;
  QString _normalStateColor;
};
