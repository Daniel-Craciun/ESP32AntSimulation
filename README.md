| Supported Targets | ESP32 | ESP32-C2 | ESP32-C3 | ESP32-C5 | ESP32-C6 | ESP32-C61 | ESP32-H2 | ESP32-P4 | ESP32-S2 | ESP32-S3 |
| ----------------- | ----- | -------- | -------- | -------- | -------- | --------- | -------- | -------- | -------- | -------- |

# ESP32 Ant Simulation

This project was designed to model a simple ant simulation in esp-idf v5.4.0 and C++ using WS2812 (or equivalent) LED outputs to display the simulation.


## Hardware Required

* An ESP32 board (all types should work).
* A USB cable for Power supply and programming.
* A suitable WS2812 (or equivalent) LED output source.
* (Simulation was tested on the [M5Stack Neo HEX 37 RGB LED Board WS2812C](https://thepihut.com/products/m5stack-neo-hex-37-rgb-led-board-ws2812)).


## Simulation Rules

* Worker ants will aim to find food and deliver them to the queen ant.
* Worker ants can breed with the queen ant or other worker ants (higher chance to breed with the queen than the workers).
* Breeding with ants will produce eggs which will eventually hatch over a given time period.
* Eggs can either produce worker ants or queen ants, but worker ants hatching is the more probable event.
* Worker ants and queen ants will die if they do not eat enough food.

## How To Change The Simulation Behaviour

* All simulation parameters are defined in `include/simConfig.h`
* `simConfig.h` is also where the LED count and LED GPIO pin should be entered in.

## Running The Simulation

* Red LEDs represent worker ants.
* Green LEDs represent food clusters
* Blue LEDs represent queen ants.
* White LEDs represent unhatched eggs.
* Yellow LEDs represent ants about to die.
* Purple LEDs represent ants breeding.

Below are a few examples of the simulation running.

This example shows an egg in the hatching process.

![Ant Egg](docs/AntEgg.JPG)

This example shows a worker ant and queen ant breeding.

![Breeding](docs/QueenAndAntBreeding.JPG)

This example shows an ant about to die (within a few moves).

![Saturated ant](docs/SaturatedAnt.JPG)