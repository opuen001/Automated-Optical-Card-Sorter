# Automated-Optical-Card-Sorter

A standalone, dual-microcontroller mechatronic system that optically classifies and sorts *Magic: The Gathering* (MTG) cards by color without an external PC or cloud service. Built for ME133 (Introduction to Mechatronics) at UC Riverside.

 ![Assembled Card Sorter](images/fully-assembled.png)

## Key Results
* **96% End-to-End Sorting Accuracy** (96/100 cards) across 5 randomized 20-card trials.
* **97% Calibration Accuracy** across a 100-card reference dataset (20 per color).
* **Fully On-Device Classification:** Zero external compute—all image processing, thresholding, and motor actuation run locally on an ESP32-CAM and Arduino Uno R4 WiFi.

---

## System Architecture

 ![Wiring Schematic](images/Wiring.png)

1. **User Input:** The operator selects a target color (Red, Blue, Green, White, or Black) using 5 pushbuttons. The Arduino Uno R4's built-in 8×12 LED matrix displays the selection (`R`, `B`, `G`, `W`, `Bk`); a second press confirms and starts sorting.
2. **Optical Sensing (ESP32-CAM):** On receiving a `SNAP` command over UART, the ESP32-CAM flushes the stale buffer, captures a fresh QVGA (320×240) RGB565 frame with locked manual exposure/white balance, and computes average and peak RGB values across a 111×38 pixel region of interest (ROI) masked to the card's mana symbol.
3. **Inter-Processor Communication:** Data is transmitted over 115200-baud hardware UART (`Serial1` on Uno R4 D0/D1 ↔ `Serial2` on ESP32-CAM GPIO 14/15). A resistive voltage divider ($R_1 = 220\ \Omega$, $R_2 = 440\ \Omega$) steps the Uno's 5V TX signal down to 3.33V to protect the 3.3V ESP32-CAM RX pin.
4. **Actuation:** The Uno R4 classifies the card and drives a 28BYJ-48 stepper motor (2048 steps/rev at 10 RPM) via a ULN2003 Darlington driver—rotating clockwise for a match and counterclockwise for a reject.

---

## Hardware & Bill of Materials
* **Vision MCU:** AI-Thinker ESP32-CAM
* **Control MCU:** Arduino Uno R4 WiFi
* **Actuator & Driver:** 28BYJ-48 5V Stepper Motor + ULN2003 Driver Board
* **Interface & Circuitry:** 5× tactile pushbuttons, 220 Ω & 440 Ω resistors (UART level shifting), 5V USB power rail
* **Mechanical:** 3D-printed card housing, mana-symbol optical mask, 4-spring-loaded feed platform, and stepper pusher

---

## Color Classification Algorithm

Raw RGB values overlapped heavily across colors due to lighting and print variance. Using a 100-card calibration set (20 per color), we engineered a lightweight decision tree based on normalized channel ratios ($r_{GR} = G_{avg}/R_{avg}$, $r_{BG} = B_{avg}/G_{avg}$) and a linear peak-intensity boundary to separate Black from White:

| Step | Condition | Classification |
| :--- | :--- | :--- |
| 1 | $r_{GR} < 1.05$ | **Red** |
| 2 | $r_{GR} > 1.19$ and $r_{BG} > 0.45$ | **Blue** |
| 2 | $r_{GR} > 1.19$ and $r_{BG} \le 0.45$ | **Green** |
| 3 | $1.05 \le r_{GR} \le 1.19$ and $R_p - 1.25 B_p \ge 74$ | **White** |
| 3 | $1.05 \le r_{GR} \le 1.19$ and $R_p - 1.25 B_p < 74$ | **Black** |

 ![Color Ratios](images/color-ratios.png)
 ![Black vs White](images/black-vs-white.png)

---

## Validation Results

| Trial | Cards Sorted Correctly | Accuracy |
| :---: | :---: | :---: |
| 1 | 19 / 20 | 95% |
| 2 | 20 / 20 | 100% |
| 3 | 19 / 20 | 95% |
| 4 | 20 / 20 | 100% |
| 5 | 18 / 20 | 90% |
| **Total** | **96 / 100** | **96%** |

All four misclassifications occurred between Black and White cards due to print-finish variance; expanding the calibration dataset (e.g., to 500+ cards) would further tighten the peak-value decision boundary.

---

## Engineering Challenges & Design Iterations
* **3D-Printed Tolerances:** Tight initial clearances caused cards to bind on the spring-loaded platform. Removing 1 mm from card-contact walls eliminated jams while preserving optical alignment.
* **ESP32-CAM Flashing Workaround:** Because the Uno R4's USB port connects directly to its MCU, it cannot act as a USB-to-UART passthrough. We flashed the ESP32-CAM using an Uno R3 (holding its ATmega328P in reset) before integrating it with the R4.
* **Multi-Card Ejection & Edge Wear:** Narrowed the exit slot geometry to prevent double-feeds, and modified the stroke to eject cards halfway for manual retrieval—eliminating edge fraying during high-volume sorting.
* **Stepper Torque Limits:** Bench testing showed step skipping at 12–15+ RPM, so operating speed was capped at 10 RPM (2.93 ms/step) for deterministic positioning.
