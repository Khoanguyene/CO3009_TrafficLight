# CO3009 Traffic Light

Course project for a two-road traffic light controller on the Waveshare XNUCLEO-F103RB (STM32F103RB).

The current firmware tests programming and GPIO on the board. After flashing, LED1 on PA5 toggles every 250 ms.

## Build

1. Clone this repository.
2. In STM32CubeIDE, select **File → Open Projects from File System** and select the cloned folder.
3. In `CO3009_TrafficLight.ioc`, check the **NUCLEO-F103RB** board configuration and **System Core → SYS → Debug → Serial Wire**.
4. Right-click the project and choose **Build Project**.

## Flash

1. Connect the board to the PC with a USB data cable through the ST-LINK port.
2. Right-click the project and choose **Run As → STM32 Cortex-M C/C++ Application**.
3. When flashing completes, LED1 should switch on and off repeatedly. In a debug session paused at `main()`, press **Resume (F8)**.

`Core/` contains the application and startup code. `Drivers/` contains the STM32 HAL and CMSIS files.
