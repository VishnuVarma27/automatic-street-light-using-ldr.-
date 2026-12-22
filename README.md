# automatic-street-light-using-ldr.-
Automatic Street Light Using LDR Sensor

Introduction

This project demonstrates an automatic street light system using an LDR sensor and Arduino Uno.

Components Required

1. Arduino Uno
2. LDR Sensor Module
3. Red LED
4. 220 Ohm Resistor
5. Jumper Wires

Working Principle

The LDR sensor detects the surrounding light intensity and sends an analog signal to the Arduino Uno.

When it becomes dark, the Arduino turns ON the LED. When there is sufficient light, the Arduino turns OFF the LED.

Connections

- LDR VCC → Arduino 5V
- LDR GND → Arduino GND
- LDR AO → Arduino A0
- LED positive leg → 220 Ohm resistor → Arduino D9
- LED negative leg → Arduino GND

Program

The Arduino program reads the LDR sensor value and controls the LED automatically.

Simulation

The project was designed and tested using Wokwi.