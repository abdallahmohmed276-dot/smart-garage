# Smart Garage

A garage occupancy counter on an ATmega8535, built and simulated in Proteus 8. Two buttons count cars in and out, a 7-segment display shows how many places are taken, and a green and a red LED show whether the garage still has a free space or is full.

garage_system.cpp, the firmware that Proteus runs on the microcontroller.

## Overview

- Input: two push buttons, entry on PD0 and exit on PD1, each with a 10 k pull-down resistor to ground
- Debounce: 20 ms delay, re-check the pin, then a wait-until-release loop and another 20 ms
- Counter: 0 to 9, saturating. Entry increments only while the count is below 9, exit decrements only while it is above 0
- Display: the count goes out on PA0-PA3 as BCD into a 74LS48 decoder driving a common-cathode 7-segment display
- Indicators: PB0 (green) means a space is available, PB1 (red) means the garage is full, both through a 330 ohm series resistor
- Clock: 1 MHz from the internal RC oscillator, F_CPU 1000000UL

The firmware disables the internal pull-ups on PORTD (`PORTD &= ~(1 << PD0)` and the same for PD1), so the external 10 k resistors are what hold the button pins low. A pressed button pulls its pin to +5 V, which is what the code reads as a press.

The simulation is not a redrawing of the code: garage.DSN loads firmware.hex into the ATmega8535, and that hex is the PlatformIO build of garage_system.cpp. What Proteus runs is this source.

## Pin map

| Port pin | Package pin | Function | Connected to |
| --- | --- | --- | --- |
| PD0 | 14 | Entry button input | Button to +5 V, 10 k pull-down to ground |
| PD1 | 15 | Exit button input | Button to +5 V, 10 k pull-down to ground |
| PA0 | 39 | BCD bit 0 (LSB) | 74LS48 input A (pin 7) |
| PA1 | 38 | BCD bit 1 | 74LS48 input B (pin 1) |
| PA2 | 37 | BCD bit 2 | 74LS48 input C (pin 2) |
| PA3 | 36 | BCD bit 3 (MSB) | 74LS48 input D (pin 6) |
| PB0 | 1 | Space available LED | Green LED D1, 330 ohm R3 |
| PB1 | 2 | Garage full LED | Red LED D2, 330 ohm R4 |

Only PA0-PA3 and PB0-PB1 are set as outputs (DDRA and DDRB), and PD0-PD1 are set as inputs (DDRD). `PORTA = COUNT` writes the whole port, but the upper four bits stay inputs, so only the four BCD lines drive anything.

## Components

| Designator | Part | Role |
| --- | --- | --- |
| U2 | ATmega8535 | Microcontroller running firmware.hex at 1 MHz |
| U1 | 74LS48 | BCD to 7-segment decoder, common-cathode driver |
| 7-segment display | 7SEG-COM-CATHODE | Shows the count, common pin to ground |
| D1 | LED-GREEN | Space available, driven from PB0 through R3 |
| D2 | LED-RED | Garage full, driven from PB1 through R4 |
| R1, R2 | 10 k | Pull-downs, one per push button |
| R3, R4 | 330 ohm | Series resistors for the green and red LEDs |
| Buttons | BUTTON | Entry and exit push buttons to +5 V |
| VCC, GND | Power rails | 5 V supply and ground |

## What the code does

The main loop reads PD0 first. When the pin is high it waits 20 ms and reads again, so a bouncing contact cannot count twice. If the pin is still high and the count is below 9, the count goes up, then the loop waits until the button is released and waits another 20 ms before going on. The exit button on PD1 works the same way with the count going down, stopping at 0.

After the buttons, `PORTA = COUNT` puts the count on the BCD lines, and the LED block checks whether the count reached 9. At 9 the red LED is switched on and the green one off; at any other count the green LED is on and the red one off. So the moment the ninth car goes in, the display shows 9 and the red LED takes over from the green.

The display itself does the BCD decoding in hardware: the 74LS48 takes the four bits and drives the seven segments, so the firmware never builds a segment pattern.

## Schematic

![Proteus schematic of the Smart Garage circuit](smart-garage-schematic.jpg)

The schematic as drawn in Proteus 8: the ATmega8535 in the middle, the 74LS48 and the 7-segment display on the right, the two buttons with their 10 k pull-downs on the left, and the green and red LEDs on PB0 and PB1.

## Firmware

![The firmware source](smart-garage-code.png)

The firmware in full: port setup, the two debounced button blocks, the BCD output and the LED status block.

## Files

| File | Description |
| --- | --- |
| garage_system.cpp | Firmware source, ATmega8535 at 1 MHz |
| firmware.hex | Compiled firmware that Proteus loads into the MCU |
| garage.DSN | Proteus 8 schematic and simulation |
| garage.PWI | Proteus watch window layout |
| smart-garage-schematic.jpg | The schematic as drawn in Proteus |
| smart-garage-code.png | The firmware source |

GitHub cannot preview Proteus files, which is why a screenshot of the schematic is included above.

## How to run

Requires Proteus 8 (the design was made in Proteus 8 Professional).

Open garage.DSN, then press the play button at the bottom left to start the simulation. Press the entry button to add a car and the exit button to remove one: the display counts from 0 to 9, and at 9 the red LED lights and the green one goes out.

If Proteus reports that it cannot find the program file, the DSN is still pointing at the build folder on the original machine. Open the ATmega8535 properties, set Program File to firmware.hex from this repository, and run again. The fuses are already set for the internal RC oscillator at 1 MHz (CKSEL = 1), which is the clock the firmware was built for.

To rebuild the hex from source you need avr-gcc with an ATmega8535 target and `-DF_CPU=1000000UL`, or PlatformIO with `board = ATmega8535`. Building at a different clock speed changes the debounce delays, since `_delay_ms` depends on F_CPU.
