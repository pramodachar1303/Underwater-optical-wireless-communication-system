# Underwater Optical Wireless Communication (UOWC) System

An Arduino-based **Underwater Optical Wireless Communication** prototype that transmits 3-bit switch states through water using a **38 kHz modulated infrared (IR) optical link** and displays the received states on LEDs.

*Department of Electronics & Communication Engineering (ECE), PESITM, Shivamogga — December 2024*

---

## Overview

Radio frequency (RF) waves attenuate rapidly underwater, and acoustic links suffer from low data rates and high latency. This prototype demonstrates wireless communication through water using light:

- **Transmitter:** Reads **3 input switches** (`A0`–`A2`), sends corresponding ASCII characters over UART at **1200 baud**, and modulates them onto a **38 kHz carrier** (`Pin 9`) driving an **IR LED** via a **BC547** transistor.
- **Channel:** Clear plastic container tested with **normal water**, **salt water**, and **oil + salt water** at **1 ft** and **2 ft**.
- **Receiver:** A **TSOP1738** 38 kHz IR receiver module demodulates the optical signal into serial data (`RX`, `Pin 0`) for the second Arduino, which switches **3 output LEDs** (Yellow, Green, Red) on `Pins 4–6`.

```mermaid
flowchart LR
    A["3 Switches<br/>(A0, A1, A2)"] --> B["Arduino TX<br/>(1200 baud UART +<br/>38 kHz on Pin 9)"]
    B --> C["BC547 Driver +<br/>IR LED"]
    C -->|"Water Channel<br/>(1 ft / 2 ft)"| D["TSOP1738<br/>(38 kHz IR Receiver)"]
    D --> E["Arduino RX<br/>(Pin 0 / RX)"]
    E --> F["3 LEDs<br/>(Pins 4, 5, 6)"]
```

---

## Repository Files

| File | Description |
| :--- | :--- |
| `transmitter.ino` | Original transmitter code from the project report |
| `receiver.ino` | Original receiver code from the project report |
| `transmitter_fixed.ino` | Improved transmitter (`INPUT_PULLUP`, `Serial.write`, faster 50 ms gap) |
| `receiver_fixed.ino` | Improved receiver (`Serial.available()` check, clean `switch` decoding) |
| `report.pdf` *(optional)* | Copy your project report PDF here before pushing to GitHub |

---

## Hardware Components

- **2 × Arduino Uno / Nano** (ATmega328P)
- **IR LED** (transmitter)
- **TSOP1738** 38 kHz IR receiver module
- **BC547** NPN transistor (IR LED driver)
- **3 × Push buttons / switches** (transmitter input)
- **3 × LEDs** — Yellow, Green, Red (receiver output)
- **Resistors:** `100 Ω`, `330 Ω`, `1 kΩ`, `10 kΩ`
- **2 × Breadboards**, jumper wires, power supply / 9V battery
- **Clear plastic water container** for testing

---

## Pin Mapping & Command Protocol

| Switch | TX Pin | `LOW` Sends | `HIGH` Sends | RX LED | RX Pin | Action |
| :--- | :---: | :---: | :---: | :--- | :---: | :--- |
| `SW1` | `A0` | `'@'` | `'#'` | `LED1` | `4` | ON / OFF |
| `SW2` | `A1` | `'$'` | `'w'` | `LED2` | `5` | ON / OFF |
| `SW3` | `A2` | `'f'` | `'%'` | `LED3` | `6` | ON / OFF |

- **Carrier Signal (TX):** `Pin 9` (`tone(9, 38000)` — 38 kHz)
- **Serial Baud Rate:** `1200 baud` (`TX` on `Pin 1`, `RX` on `Pin 0`)

---

## How to Run

1. Open the `.ino` files in the **Arduino IDE**. *(If prompted, allow the IDE to place each sketch inside a matching folder name.)*
2. **Recommended:** Use `transmitter_fixed.ino` and `receiver_fixed.ino` on hardware:
   - `INPUT_PULLUP` prevents floating switch pins even without external 10 kΩ pull-up resistors.
   - `Serial.write()` sends 1 clean byte instead of `Serial.println()` (which adds `\r\n`).
   - `50 ms` gap between bytes cuts full-scan delay from ~3 s down to ~150 ms while giving the TSOP1738 AGC recovery time.
   - `Serial.available() > 0` prevents invalid reads on the receiver.
3. **Important:** Disconnect wires from **Pin 1 (`TX`)** on the transmitter and **Pin 0 (`RX`)** on the receiver while uploading code over USB, then reconnect them afterward.
4. Select **Board: Arduino Uno** (or **Nano**) and the correct **COM Port**, then upload each sketch to its respective board.

---

## Experimental Results (From Report)

Recorded LED activation times across different water media using the original code:

| Medium | Distance | Yellow LED | Green LED | Red LED |
| :--- | :---: | :---: | :---: | :---: |
| **Normal Water** | 1 ft | 3.48 s | 1.42 s | 2.43 s |
| **Normal Water** | 2 ft | 2.26 s | 1.67 s | 2.35 s |
| **Salt Water** | 1 ft | 1.26 s | 3.27 s | 1.48 s |
| **Salt Water** | 2 ft | 1.11 s | 2.49 s | 2.77 s |
| **Oil + Salt Water** | 1 ft | 2.94 s | 1.41 s | 1.00 s |
| **Oil + Salt Water** | 2 ft | 1.26 s | 3.27 s | 1.48 s |

> **Technical note:** Because all three output LEDs are on the receiver side driven by the same IR link, the ~1–3.5 s variation in the original test is primarily due to the `delay(1000)` sequential polling loop (~3 s per cycle) in `transmitter.ino`. The improved `transmitter_fixed.ino` reduces this cycle to ~150 ms.

---

## Limitations & Future Scope

- **Optical wavelength:** Water absorbs 940 nm infrared light rapidly; switching to **blue or green visible light (450–520 nm)** with a photodiode receiver enables much longer underwater ranges.
- **TSOP1738 AGC:** Designed for bursty remote signals; keep the IR LED off when UART `TX` is idle (`HIGH`) so the receiver does not suppress incoming pulses.
- **Upgrades:** Expand to 4-bit or multi-byte data display (LCD / 7-segment), add bidirectional acknowledgement, and house the TX/RX modules in sealed waterproof enclosures.

---

## References

1. H. Kaushal and G. Kaddoum, *"Underwater Optical Wireless Communication,"* IEEE Access, vol. 4, pp. 1518–1547, 2016.
2. Z. Zeng, S. Fu, H. Zhang, Y. Dong, and J. Cheng, *"A Survey of Underwater Optical Wireless Communication,"* IEEE Communications Surveys & Tutorials, vol. 19, no. 1, pp. 204–238, 2017.
3. S. Han, Y. Noh, R. Liang, R. Chen, Y.-J. Cheng, and M. Gerla, *"Evaluation of Underwater Optical-Acoustic Hybrid Network,"* China Communications, vol. 11, no. 5, pp. 49–59, May 2014.
4. C. T. Geldard, E. Guler, A. Hamilton, and W. O. Popoola, *"An Empirical Comparison of Modulation Schemes in Underwater Optical Wireless Communications,"* Journal of Lightwave Technology.
