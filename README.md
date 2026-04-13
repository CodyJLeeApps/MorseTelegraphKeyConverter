# MorseTelegraphKeyConverter
A simple Morse to USB Telegraph Key Converter that utilizes an Arduino MKR Zero to convert the key presses to mouse clicks for Morse.

## High-Level Diagram
The first version of the controller is very simple, it gets power over USB to the Arduino, then we hook up both inputs to a digital pin.
Each digital pin is internally pulled down such that when the input pin goes high the Arduino recognizes a keystroke.

![How to hook up the controller](./MorseTelegraphKey.drawio.png)