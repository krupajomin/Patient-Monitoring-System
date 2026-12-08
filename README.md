# Patient-Monitoring-System


It is a simulator in QT/C++ that generates and displays patient vital signs including:

ECG waveform
Heart Rate (BPM)
Body Temperature (°C)
Oxygen Saturation (SpO₂)

The system records simulated readings, stores them in logs, and triggers audible alarms when critical conditions are detected. The simulator demonstrates how a real patient monitoring system works by:

1.Continuously generating vital signs
2.Detecting critical patient conditions
3.Triggering alarm beeps
4.Recording all measurements and alerts
5.Providing visualization and historical analysis

This makes it suitable for medical device training, hospital monitoring demonstrations, academic projects, and healthcare software testing without requiring actual patient-monitoring hardware.

************************************************
Functional Features
************************************************
1. Vital Signs Simulation

Generate normal and abnormal patient conditions:

Parameter	Normal	Warning	Critical
Heart Rate	60-100 BPM	100-120 BPM	<50 or >120 BPM
Temperature	36.5-37.5°C	37.5-39°C	>39°C
SpO₂	95-100%	90-94%	<90%
ECG	Normal Sinus Rhythm	Irregular Rhythm	Arrhythmia
2. Real-Time Dashboard

Display:

Live ECG waveform
Current Heart Rate
Current Temperature
Current SpO₂
Patient Status Indicator

Color coding:

🟢 Normal
🟡 Warning
🔴 Critical
3. Alarm Management

When a parameter enters a critical range:

Play beep sound
Highlight affected parameter in red
Show alert message
Record event in alert log

Example:

[09:45:12] ALERT
Patient ID : P001
SpO₂ : 85%
Status : CRITICAL
Alarm : Activated

4. Log Management

Store:

Timestamp
Heart Rate
Temperature
SpO₂
ECG Status
Overall Patient Status

Sample Log:

Time	HR	Temp	SpO₂	ECG	Status
09:00	78	36.9	98	Normal	Stable
09:05	130	37.8	92	Irregular	Warning
09:10	145	39.5	85	Arrhythmia	Critical


5. Scenario Simulation

Allow users to switch between:

Healthy Patient
Fever Condition
Tachycardia
Bradycardia
Hypoxia
Cardiac Arrhythmia
Random Emergency Mode

************************************************
System Architecture
************************************************
+--------------------+
| Patient Simulator  |
+---------+----------+
          |
          v
+--------------------+
| Vital Generator    |
| HR / ECG / SpO₂    |
| Temperature        |
+---------+----------+
          |
          v
+--------------------+
| Monitoring Engine  |
| Threshold Check    |
+---------+----------+
          |
    +-----+-----+
    |           |
    v           v
+------+   +---------+
| Alarm|   | Logging |
+------+   +---------+
          |
          v
+--------------------+
| Dashboard Display  |
+--------------------+