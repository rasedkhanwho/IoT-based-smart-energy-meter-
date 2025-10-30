# IoT based smart energy meter

## 1. Introduction
This project, titled “IoT-Based Smart Energy Meter”, aims to design and implement a system that
 measures and monitors electrical parameters such as voltage, current, power, and energy
 consumption, with real-time data visualization through the Blynk IoT platform. The
 proposed system employs an ESP32 microcontroller as the central unit, interfaced with
 the ACS712 current sensor and ZMPT101B voltage sensor for accurate measurement of
 load parameters. A 16×2 LCD display with an I2C interface is used for local data display,
 while Wi-Fi connectivity allows remote monitoring via a smartphone application. The
 integration of the Blynk cloud platform provides users with live data, historical tracking,
 and an intuitive dashboard for energy usage analysis.

 ## 2. Features
- Real-time current, voltage, and power monitoring  
- Energy consumption tracking via Blynk IoT Dashboard  
- LCD display showing live readings  
- Wireless data transmission using Wi-Fi (ESP32)  
- Compact, low-cost, and energy-efficient design

## 3. Components used
### i. ESP32 Development Board
![Image](https://github.com/user-attachments/assets/7eab8c95-a5af-4364-9ed1-01a28f77b816)
 The ESP32 is a low-cost, low-power microcontroller with integrated Wi-Fi and Blue
tooth connectivity. It features multiple GPIO pins, 12-bit ADC channels, and dual-core
 processing capability. In this project, the ESP32 serves as the main controller, reading
 sensor data, performing calculations, displaying results on the LCD, and transmitting
 data to the Blynk cloud.
### ii. ZMPT101B Voltage Sensor Module
![Image](https://github.com/user-attachments/assets/dd2b7f02-ae47-4903-91bb-b68c849f8b41)
The ZMPT101B is a high-precision voltage sensor module designed for AC voltage
 measurement. It provides isolation and accurate voltage sampling through an onboard
 operational amplifier.
 
Specifications:
- Input voltage range: 0–250V AC
- Output type: Analog signal
- Onboard potentiometer for sensitivity adjustment
### iii. ACS712 Current Sensor
![Image](https://github.com/user-attachments/assets/b19ce571-a9da-40a9-9491-86b899af95b2)
 The ACS712 current sensor is based on the Hall-effect principle, capable of measuring
 both AC and DC current. It outputs an analog voltage proportional to the measured
 current.
 
Specifications:
 - current range:30A
 - Sensitivity: 66 mV/A (for 30A module)
 - Output: Analog voltage (VOUT)
 - Supply voltage: 5V DC
 ### iv. 16×2 LCD Display with I2C Interface
 ![Image](https://github.com/user-attachments/assets/75259591-65cf-435f-bbea-74a950b1f1b2)
 A 16×2 Liquid Crystal Display (LCD) is used to display real-time values of voltage,
 current, power, and energy consumption. The I2C interface simplifies wiring by reducing
 the number of required pins to only two (SDA and SCL).
 
Specifications:
 - Display: 16 characters × 2 lines
 - Operating voltage: 5V DC
 - Interface: I2C (SDA, SCL)
 - Adjustable contrast via onboard potentiometer
### v. light bulb
An AC bulb is used as the test load to measure current and voltage during operation.
 It helps verify system accuracy and sensor performance.
## 4. Software Components
### i. Arduino IDE
 The Arduino IDE is used to write, compile, and upload the source code to the ESP32
 development board. It supports the ESP32 board package and several libraries such as
 Wire.h, LiquidCrystal_I2C.h, and BlynkSimpleEsp32.h.
### ii. Blynk IoT Platform
Blynk is an IoT application that enables real-time monitoring of sensor data on mobile
 devices. It allows data visualization using widgets such as value displays and graphs.
 In this project, Blynk is used to remotely display voltage, current, power, and energy
 readings.
## 5. Block Diagram
![Image](https://github.com/user-attachments/assets/46101915-e1b5-4dc6-8ef6-9b8a3ab579d6)

## 6. Circuit Diagram
![Image](https://github.com/user-attachments/assets/cf5119e2-3ce8-475c-aee0-5839f0289427)

### Connections Overview:
 - The ACS712 current sensor output pin is connected to GPIO 34 of the ESP32
 for analog current measurement.
 - The ZMPT101B voltage sensor output is connected to GPIO 35 of the ESP32
 for AC voltage sensing.
 - The LCD display (I2C) is connected to the ESP32 using the SDA (GPIO 21)
 and SCL (GPIO 22) lines.
 - The system is powered through the ESP32’s 5V pin or via a regulated DC supply.
 - A light bulb load is connected in series with the ACS712 sensor to measure the
 current flow and voltage drop.
## 7. Practical Implementation
![Image](https://github.com/user-attachments/assets/2bc7b239-f62c-4365-a8d3-d55303febe66)
To verify the designed circuit, components were assembled on a breadboard and connected
 as per the circuit diagram. The ESP32 module interfaced with the ACS712 current sensor,
 ZMPT101B voltage sensor, and LCD display through the I2C module. The load was an
 incandescent bulb.
 ## 8. Working Principle
 The IoT-Based Smart Energy Meter monitors voltage, current, power, and energy consumption using ESP32 and sensor modules. The readings are displayed on a 16x2 LCD and sent to the Blynk IoT app for remote monitoring.

🔹 Voltage Measurement

The ZMPT101B sensor measures AC voltage from the load. It scales down the voltage to a safe analog level, which the ESP32 reads through its ADC pin. The RMS voltage is calculated from sampled analog values.

🔹 Current Measurement

The ACS712 sensor detects the current flowing through the load using the Hall effect. It outputs an analog voltage proportional to the current. The ESP32 processes this signal to determine the RMS current value.

🔹 Power Calculation

The ESP32 multiplies the measured voltage and current to calculate the instantaneous power (in watts) and displays it on the LCD and Blynk dashboard.

P =V<sub>RMS</sub> ×I<sub>RMS</sub>

🔹 Energy (Unit) Calculation

Energy consumption is determined by integrating power over time. The total unit (in kWh) is stored in EEPROM, ensuring data retention even after power loss.

🔹 IoT Data Display

All real-time data voltage, current, power, and energy are shown locally on the LCD and remotely on the Blynk IoT platform, enabling smart monitoring and analysis.
## 9. Code implementation 
The final version of the code used in this project is here.
[**View Source Code (`source_code.ino`)**](/source_code.ino)

## 10. Blynk Cloud Platform Integration
<img width="1907" height="871" alt="Image" src="https://github.com/user-attachments/assets/942fc2dc-332f-4670-b026-615502e65067" />
 The Blynk platform serves as the IoT interface for remote energy monitoring. A dash
board was created using the Blynk web and mobile app, where four virtual pins (V0–V3) were assigned to display:

 - V0: Voltage (V)
 - V1: Current (mA)
 - V2: Power (W)
 - V3: Energy (kWh)
   
 The ESP32 communicates with the Blynk cloud server via Wi-Fi, allowing users to
 observe real-time data and energy usage remotely from any location.

 ## 11. Hardware Testing and Output
 ![Image](https://github.com/user-attachments/assets/7bfe42c4-0f13-47c1-bbc1-6a7f13b67a29)
  The prototype was connected to an incandescent bulb as the load. The ESP32 module
 collected the voltage and current data from the sensors, processed them, and transmitted
the values to the Blynk IoT cloud. The LCD module displayed real-time measurements
 of voltage (V), current (A), power (W), and energy consumption (kWh).
 ### i. LCD Display Output
![Image](https://github.com/user-attachments/assets/1d38803e-a3ee-4d98-9bee-ef80095ea538)
 The LCD displayed continuous real-time values of voltage in Volt, current in Ampere,
 power in Watt, and total energy consumed in KWh. Figure shows a sample LCD
 output during operation.
 ### ii. Blynk Application Output
![Image](https://github.com/user-attachments/assets/32b1dbfe-2774-4fb8-a21b-5fcf9088cd8b)
  The same parameters were uploaded to the Blynk IoT cloud for remote monitoring.
 Figure shows the Blynk dashboard with live readings of voltage, current, power, and
 unit value.
 ## 12. Conclusion 
  The proposed system effectively integrates IoT technology into traditional energy meter
ing. The use of ESP32 allows real-time monitoring and wireless data transfer, while the
 combination of ACS712 and ZMPT101B sensors ensures accurate current and voltage
 detection. The small deviations observed (within 5–8%) are acceptable considering com
ponent tolerances, noise, and calibration precision. Overall, the project demonstrates a
 reliable and low-cost alternative to conventional energy meters with smart IoT functionality.

 
