# NumberMerge

A 4-by-4 number merging game for the STM32F429I-DISCOVERY, using its 240 x 320 RGB565 LCD, analog joystick, TouchGFX and FreeRTOS.

## Tools

- STM32CubeMX 6.19.0
- STM32CubeIDE 2.0.0
- TouchGFX 4.27.0 (including X-CUBE-TOUCHGFX 4.27.0 in CubeMX)
- STM32CubeF4 V1.28.3

The firmware sources, drivers, middleware, Designer assets, generated interface files and IDE project files are included. Local build output and generator caches are ignored.

## Simulator

Open `TouchGFX/NumberMerge.touchgfx` in TouchGFX Designer 4.27.0, generate code and select **Run Simulator**. Click PLAY to start. Use W, A, S, D to move and U to undo. The on-screen buttons can be clicked with the mouse.

Each valid move slides and merges equal tiles, updates the score and adds one tile. A run allows three single-step undo actions. EXIT opens a confirmation screen. END records the current score, and RESUME preserves the board. Up to five completed scores are kept in RAM for the current power-on session.

## Firmware

Open `NumberMerge.ioc` in STM32CubeMX for peripheral configuration. Import the existing project from the `STM32CubeIDE` folder into CubeIDE, refresh, and build the Debug configuration. The board uses ADC1 scan mode and DMA2 Stream 0 in circular mode.

| Joystick | STM32F429I-DISCOVERY |
|---|---|
| VCC | 3V3 |
| GND | GND |
| VRx | PA0 / ADC1_IN0 |
| VRy | PA5 / ADC1_IN5 |
| SW | Unconnected |

Disconnect power while wiring. Use 3.3 V joystick outputs. Adjust direction polarity or thresholds in `TouchGFX/gui/include/gui/input/Joystick.hpp` if the physical axes differ. PA0 is also associated with the USER button on this board.

## Host tests

From the repository root, with a C++11 compiler available:

```sh
g++ -std=c++11 -I TouchGFX/gui/include tests/game_logic_test.cpp TouchGFX/gui/src/game/GameLogic.cpp -o game_logic_test
./game_logic_test
g++ -std=c++11 -DSIMULATOR -I TouchGFX/gui/include tests/model_lifecycle_test.cpp TouchGFX/gui/src/game/GameLogic.cpp TouchGFX/gui/src/model/Model.cpp -o model_lifecycle_test
./model_lifecycle_test
```

Both host tests, the TouchGFX simulator build and the STM32CubeIDE Debug build have been verified. Physical LCD, joystick calibration and flashing remain to be checked on the connected board.
