
# Arduino Weather Station

An Arduino-based weather monitoring system developed using Wokwi simulation and Python graphical visualization.

## Project Overview

This project uses Arduino Uno to monitor environmental parameters through multiple sensors.

### Components
- Arduino Uno
- DHT22 Temperature and Humidity Sensor
- BMP180 Atmospheric Pressure Sensor
- LDR Photoresistor
- LCD 1602 I2C
- MicroSD Card Module

## Technologies
- Arduino / C++
- Python
- Wokwi
- PySerial
- Matplotlib
- Pandas

## Wokwi Simulation

[Open the Weather Station Simulation](https://wokwi.com/projects/464758284320332801)

![Circuit](Wokwi/simulation.jpg)

## Python Visualization

The Python application uses PySerial to receive sensor measurements and Matplotlib to display real-time graphs.

### Installation

```bash
pip install -r requirements.txt
```

### Execution

```bash
python Python/station_meteo.py
```

Configure the correct serial port and baud rate before execution.

Note: Browser-based Wokwi simulation requires an additional serial bridge for direct communication with local Python applications.

## Repository Structure

- Arduino/: Arduino source code
- Python/: Graphical visualization
- Wokwi/: Circuit configuration and image
- docs/: Project documentation

## Author

Dhifet Mohammed Amin
