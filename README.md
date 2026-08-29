# ECU CAN Communication System

## Overview

This project consists of three Electronic Control Unit (ECU) firmware modules developed using MPLAB X IDE and Embedded C.

The three ECUs communicate with each other using the **CAN (Controller Area Network)** communication protocol.

## Project Modules

### ECU1

ECU1 is responsible for:

* ADC interfacing
* CAN communication
* Character LCD (CLCD)
* Matrix keypad
* Timer0
* Interrupt handling
* Main application control

### ECU2

ECU2 is responsible for:

* ADC interfacing
* CAN communication
* Character LCD (CLCD)
* Matrix keypad
* Sensor interfacing
* CAN message handling
* Main application control

### ECU3

ECU3 is responsible for:

* ADC interfacing
* CAN communication
* Character LCD (CLCD)
* Matrix keypad
* Timer0
* Interrupt handling
* Main application control

## Communication

The ECUs communicate through the **CAN protocol** for reliable data exchange between the different ECU nodes.

CAN message identifiers are used to identify and manage the data exchanged between the ECUs.

## Peripherals Used

* ADC
* CAN
* Character LCD
* Matrix Keypad
* Timer0
* External/Internal Interrupts
* Sensors

## Development Environment

* **IDE:** MPLAB X IDE
* **Programming Language:** Embedded C
* **Microcontroller:** Microchip MCU
* **Communication Protocol:** CAN

## Project Structure

```text
ECU-CAN-System/
│
├── Ecu1.X/
├── Ecu2.X/
└── Ecu3.X/
```

## Applications

This project demonstrates multi-ECU communication using CAN and integration of multiple embedded peripherals in an automotive-style ECU architecture.

## Author

Embedded Systems Project
