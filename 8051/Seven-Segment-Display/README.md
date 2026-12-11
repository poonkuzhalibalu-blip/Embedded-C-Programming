# Seven-Segment Display Interfacing with 8051

## Aim
To interface a seven-segment display with the 8051 microcontroller and display numerical digits and alphabets using Embedded C programming.

## Description
This experiment demonstrates interfacing a Common Cathode (CC) seven-segment display with the 8051 microcontroller. A lookup table is used to generate the required segment patterns to display digits from 0–9 and alphabets from A–Z.

The patterns are sent through Port 1 (P1) of the 8051 microcontroller. A delay function is used to control the display duration. The sequence repeats continuously.

## Components Used
- 8051 Microcontroller
- Common Cathode Seven-Segment Display
- Connecting Wires

## Software Used
- Keil µVision
- Embedded C

## Files Included
- `.c` – Embedded C source code
- Keil project files – Project configuration files

## Working
1. A lookup table stores the hexadecimal segment patterns for digits and alphabets.
2. Port 1 sends the corresponding pattern to the seven-segment display.
3. A delay is introduced between successive characters.
4. The display continuously cycles through 0–9 and A–Z.

## Learning Outcomes
- Understanding seven-segment display operation.
- Interfacing output devices with the 8051 microcontroller.
- Using lookup tables for display control.
- Practising port programming and delay generation in Embedded C.
