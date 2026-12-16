# Arduino LED Matrix Game

A two-player paddle game on an Arduino Uno and an 8×8 LED matrix. Each player moves a three-pixel paddle up or down with two buttons. The ball bounces off the top and bottom edges and changes its direction according to which part of a paddle it hits. When it reaches a side without a paddle hit, the sketch resets it near the center. This was a group submission for the Microprocessors course at Amirkabir University of Technology.

## Problem and solution

Animate two paddles and a ball on a multiplexed matrix while still responding to button presses. The game uses the timer interrupt to read the buttons, constrain each paddle to the display, and advance the ball. The foreground loop rebuilds the 8×8 frame and writes one row at a time through the column pins. This gives the two time scales separate jobs. The timer advances the game, and scanning displays the latest state.

```mermaid
flowchart LR
    buttons["Four player buttons"] --> tick["Timer updates paddles and ball"]
    tick --> positions["Current game positions"]
    positions --> buffer["Compose the 8×8 frame"]
    buffer --> scan["Scan rows and columns"]
```

[Arduino implementation](microLAB4/microLAB4.ino)

## What appears on the matrix

![Three LED matrix frames showing the ball approach the right paddle and bounce left](docs/led-matrix-frames.png)

The diagram uses frame buffers copied from the sketch with both paddles stationary. The colors distinguish the ball, paddles and unlit cells in the diagram. The timer interrupt updates the paddles and ball, then the main loop writes their positions into the matrix buffer and scans the rows.

## How one line of the frame lights up

![Row 5 is held low while columns 1, 4, and 8 light the two paddles and the ball](docs/row-scan.png)

In the opening state, the two paddles and the ball share physical row 5. For that row's turn, the sketch holds its row output **LOW** and drives columns 1, 4 and 8 **HIGH** from the frame buffer. Each row slot lasts about 1 ms. Timer1 uses a 256× prescaler and a compare value of 10,000 on the Uno's 16 MHz clock. The interrupt resets the count and advances the game roughly every 160 ms, giving the foreground loop time to display the same game state across multiple scans. The archived scan loop also attempts a ninth iteration, even though the frame buffer has eight rows. That iteration deselects all eight rows and reads past the buffer. The figure shows one of the eight in-bounds row slots.

## Pin map

| Signal | Uno connections |
| --- | --- |
| Rows 1–8 | D2–D9 |
| Columns 1–8 | D10–D13, A0–A3 |
| Player 1 down and up | A4, A5 |
| Player 2 down and up | D1, D0 |

## Run in Proteus

1. Open [the sketch](microLAB4/microLAB4.ino) in Arduino IDE. Select **Arduino Uno** and install the **Keypad** library if needed.
2. Use **Sketch → Export Compiled Binary** to generate the HEX file.
3. Open [the circuit project](proteus/MP%20project.pdsprj), open the Uno component properties and select the exported HEX as its **Program File**.
4. Start simulation and use each player's buttons to move their paddle. Watch the display as the ball reaches either side.
