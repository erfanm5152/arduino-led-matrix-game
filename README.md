# Arduino LED Matrix Game

A two-player paddle game that scans an 8×8 LED matrix on an Arduino Uno. Two inputs per player move the paddles while the sketch updates the ball and draws each frame. This was a group submission for the Microprocessors course at Amirkabir University of Technology.

| Signal | Uno connections |
| --- | --- |
| Rows 1–8 | D2–D9 |
| Columns 1–8 | D10–D13, A0–A3 |
| Player 1 down and up | A4, A5 |
| Player 2 down and up | D1, D0 |

Open `microLAB4/microLAB4.ino` in Arduino IDE and build for an Arduino Uno with the Keypad library available. To run the Proteus model, export the compiled HEX from Arduino IDE and select that local program file in the Uno properties of `proteus/MP project.pdsprj`.
