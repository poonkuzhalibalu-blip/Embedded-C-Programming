# 4×4 Keypad Interfacing with 8051 – Calculator

## Aim
To interface a 4×4 matrix keypad and a 16×2 LCD with the 8051 microcontroller and perform basic arithmetic operations using Embedded C.

## Description
This experiment demonstrates interfacing a 4×4 matrix keypad with the 8051 microcontroller. The keypad is used to enter numerical values and select arithmetic operators. A 16×2 LCD displays the entered operands, selected operator and calculated result.

The program performs addition, subtraction, multiplication and division of two single-digit numbers. It also handles negative subtraction results and division-by-zero errors.

## Hardware Connections

### Keypad
- Rows: P1.0 – P1.3
- Columns: P0.0 – P0.3

### LCD (16×2)
- Data Lines: Port 2 (P2)
- RS: P3.7
- RW: P3.6
- EN: P3.5

## Keypad Configuration
- A – Addition (+)
- B – Subtraction (-)
- C – Multiplication (*)
- D – Division (/)
- E – Start a new calculation

## Software Used
- Keil µVision
- Embedded C

## Working
1. The 8051 scans the keypad rows and columns to detect key presses.
2. The first numerical input is displayed on the LCD.
3. An arithmetic operator is selected.
4. The second numerical input is entered.
5. The microcontroller performs the selected arithmetic operation.
6. The result is displayed on the LCD.
7. Pressing E starts a new calculation.

## Learning Outcomes
- Understanding matrix keypad interfacing.
- Implementing row-column scanning techniques.
- Interfacing a 16×2 LCD with the 8051.
- Performing arithmetic operations using Embedded C.
- Understanding key detection and debouncing.
