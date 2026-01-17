# NXP S32K314 T-BOX Project Learning Roadmap

## 1. Architecture Overview
This project is a **Telematics Box (T-BOX)** application based on the **NXP S32K314** microcontroller.

| Feature | Description |
| :--- | :--- |
| **MCU** | **S32K314** (Arm Cortex-M7 @ 160MHz) |
| **Focus** | Automotive Safety (ASIL B/D) & Security (HSE) |
| **OS** | **FreeRTOS** (Real-Time Operating System) |
| **Drivers** | **NXP RTD** (Real-Time Drivers) - *MCAL / AUTOSAR compliant* |
| **IDE/Tools**| likely S32 Design Studio & S32 Configuration Tools |

---

## 2. Comparison: STM32 vs. NXP S32K3

| Concept | STM32 (Standard) | NXP S32K3 (Automotive) |
| :--- | :--- | :--- |
| **Config Tool** | STM32CubeMX (`.ioc`) | S32 Config Tools (`.mex`) |
| **Drivers** | HAL / LL | RTD (Real-Time Drivers) |
| **Structure** | Simple C files | Components (Mcal, Platform, Board) |
| **Core** | Cortex-M3/M4/M7 | Cortex-M7 (often Lockstep) |
| **Pin Mux** | GPIO Settings | SIUL2 (Signal Integration Unit) |

---

## 3. Project Structure Breakdown

- **`SBOX.mex`**: The central configuration file (Pins, Clocks, Peripherals). This is your "CubeMX" file.
- **`src/main.c`**: Entry point. Init hardware -> Start FreeRTOS Scheduler.
- **`src/app/`**: Application Modules:
    - **`GPS/`**: Positioning logic.
    - **`tboxcan/`**: Vehicle communication.
    - **`ethernet/`**: Networking.
    - **`bluetooth/`**: Wireless connectivity.
    - **`update/`**: Firmware update logic.
- **`RTD/`**: The low-level drivers (ADC, CAN, SPI, UART, etc.).
- **`board/`**: Generated pin/clock initialization code.

---

## 4. Next Steps to "Completely Understand"
We will tackle these one by one:
1.  **Hardware Config**: Open/View `SBOX.mex` to see how pins and clocks are set up.
2.  **Startup Flow**: Trace `main.c` from reset to `vTaskStartScheduler()`.
3.  **Application Logic**: Pick one module (e.g., `tboxcan` or `GPS`) and trace its execution.
4.  **RTOS Tasks**: Identify what tasks are running and how they communicate.
