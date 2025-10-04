# TEMPERATURE_MONITORING_ALARTING
This project monitors real-time water temperature using a sensor, blinks a green LED until a user-defined threshold is reached, activates a red LED and buzzer when the alert temperature is met, continuously displays the current temperature on a 16x2 I2C LCD, and accepts the threshold value via the Serial Monitor for dynamic control.
# 🌡️ Temperature Monitoring & Alerting System (Arduino UNO)

## Overview
This project implements a temperature monitoring and alerting system using Arduino UNO and a temperature sensor. It continuously tracks ambient temperature and triggers alerts when readings exceed a defined threshold. Ideal for safety-critical environments, smart homes, and embedded learning. The repository includes source code, documentation, pin mapping, and circuit visuals for easy replication and understanding.

## Tech Stack
- Arduino UNO (`TEMPERATURE_MONITORING_ALARTING.ino`, `Temperature_monitoring_alert_2.ino`)
- Temperature sensor (e.g., LM35 or DHT11)
- Buzzer or LED for alert output
- Excel for pin configuration
- Word documentation for system overview

## Files Included
- `TEMPERATURE_MONITORING_ALARTING.ino`: Arduino sketch for temperature monitoring and alert logic
- `Temperature_monitoring_alert_2.ino`: Alternate or updated version of the Arduino sketch
- `TEMPERATURE_MONITORING_ALARTING_DOC.docx`: Detailed documentation of system design and operation
- `TEMPERATURE_MONITORING_ALARTING_PIN.png`: Pin mapping visual
- `temperature_monitoring_alerting_image.jpg`: Photo of the physical setup
- `circuit_image(13).png`: Circuit diagram
- `README.md`: Project overview and instructions

## Highlights
- Real-time temperature monitoring with threshold-based alerting
- Dual sketch versions for experimentation or refinement
- Modular code structure for easy customization
- Clear documentation and pin mapping for reproducibility
- Visual assets for hardware setup and circuit layout

## How It Works
- The temperature sensor reads ambient temperature and sends data to the Arduino
- Arduino compares the reading against a preset threshold
- If the temperature exceeds the limit, an alert is triggered via buzzer or LED
- Circuit and pin mapping ensure accurate signal flow and control

## Author
**Manohar** – Embedded Systems Enthusiast  
📫 [GitHub Profile](https://github.com/manohar146)
