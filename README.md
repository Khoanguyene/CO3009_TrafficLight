# CO3009 Traffic Light

Two-road traffic light controller on the Waveshare XNUCLEO-F103RB. A 10 ms TIM2 interrupt drives the cooperative scheduler. A DHT20 and a 16x2 I2C LCD share the red Grove I2C ports. The measured 7-bit addresses are `0x38` for the DHT20 and `0x21` for the LCD.

The demonstrated firmware is recorded at tag `v1.0-final` (commit `c2236ad`).

## Build and flash

1. In STM32CubeIDE, choose **File → Open Projects from File System** and select the repository folder.
2. In `CO3009_TrafficLight.ioc`, check the **NUCLEO-F103RB** board and **System Core → SYS → Debug → Serial Wire**.
3. Right-click the project and choose **Build Project**.
4. Connect the board through its ST-LINK USB port and choose **Run As → STM32 Cortex-M C/C++ Application**. In a debug session paused at `main()`, use **Resume (F8)**.

## Operation

| Mode | LCD | Controls |
| --- | --- | --- |
| Automatic | Per-road color and countdown, plus DHT20 temperature and humidity | The controller alternates the two roads. Press D7 for Manual. |
| Manual | Per-road color, plus DHT20 temperature and humidity | Press D8 to advance one phase, after the amber or all-red interval has elapsed. Press D7 for Timing Adjustment. |
| Timing Adjustment | Selected color and all three durations in seconds | Press D8 to select red, green or amber. Press D9 to increase or D10 to decrease by one second. Press D7 to apply and return to Automatic. An invalid combination keeps the controller in Timing Adjustment. |

Every mode switch sets both roads to red first. After power-up the controller starts in Automatic with red at 7 s, green at 3 s and amber at 2 s. With these default durations, both roads are red for 1 s between opposing turns. A setting can be applied when `red >= green + amber + 2 s`. Each all-red interval is `(red - green - amber) / 2`. Invalid settings leave the applied durations intact. Settings are stored in RAM, so reset restores the defaults.

## Source layout

- `Core/Src/main.c` joins the scheduler, buttons, state machines and display tasks.
- `Core/Src/fsm_*.c` implements the three modes. `global.c` contains shared timings and the phase-to-color mapping.
- `Core/Src/` and `Core/Inc/` also contain the scheduler, software timer, button, traffic light, DHT20 and LCD modules.
- `Drivers/` contains the STM32 HAL and CMSIS files.
