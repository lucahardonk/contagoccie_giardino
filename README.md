# Contagocce Giardino

A smart rain gauge that measures how many millimetres of rain have fallen and, through a relay, suspends the garden irrigation until the field has had time to drain.

![Type: Personal project](https://img.shields.io/badge/Type-Personal%20project-blue)
![Status: In use](https://img.shields.io/badge/Status-In%20use-brightgreen)
![Category: Embedded](https://img.shields.io/badge/Category-Embedded-purple)
![Arduino](https://img.shields.io/badge/Arduino-00878F?logo=arduino&logoColor=white)

![Contagocce Giardino poster: rain gauge with green "irrigation allowed" and red "irrigation suspended" lights](project_poster.png)

## 📚 Contents

- [Project Description](#project-description)
- [How it works](#operation)
- [Technology and engineering decisions](#technology)
- [Project structure](#structure)
- [File guide](#files)
- [Installation and setup](#setup)
- [Hardware and components](#hardware)
- [Authors and contributions](#authors)
- [Future work](#future)

<a id="project-description"></a>
## 🎯 Project Description

This was the **first of my smart-home projects**. A normal irrigation timer waters the garden even right after a storm, which wastes water and soaks the lawn.

Contagocce ("dropper") counts how much rain has actually fallen. It then blocks the irrigation for as long as that water needs to drain from the field. It's simple but effective: it's still in use today, now in an **Ethernet version connected to my smart home**.

<a id="operation"></a>
## ⚙️ How It Works

1. **Counting the rain.** The rain gauge contains a small tipping bucket. Every time it fills, it tips and closes a contact, and the Arduino counts each contact on a hardware interrupt. One tip = **0.4 mm** of rain.
2. **Immediate stop.** As soon as more than 2 tips are counted, the relay opens the irrigation circuit. The **red LED** turns on to show that irrigation is suspended.
3. **Daily decision.** Every 24 hours, the total rain decides how long irrigation stays blocked:

   | Rain in the last 24 h | Irrigation suspended for |
   | --- | --- |
   | ~1.2 – 2.0 mm | 1 day |
   | ~2.4 – 4.0 mm | 2 days |
   | > 4.3 mm | 3 days |

4. **Back to normal.** When the waiting time is over, the counter resets, the relay closes again and the **green LED** shows that irrigation is allowed.

<a id="technology"></a>
## 🛠️ Technology and Engineering Decisions

| Technology or component | Role in this build | What I personally did |
| --- | --- | --- |
| Arduino | Counts rain, decides, drives the relay | Wrote the firmware and calibrated the mm-per-tip value |
| Tipping-bucket rain gauge (pluviometer) | Turns rain into contact pulses | Wired its reed contact to interrupt pin 3 with an internal pull-up |
| Relay module | Cuts the irrigation controller's circuit | Wired it in series with the existing irrigation system |
| Red / green LEDs | Status at a glance | Added "suspended" / "allowed" indicators |

### 🔍 Engineering Spotlight: Hardware interrupts

**Why I used it:** a bucket tip is a very short pulse. If the program only checked the input from time to time inside a slow loop, it would miss rain.

**Implementation:**
- The contact is connected to pin 3 with `INPUT_PULLUP`, and `attachInterrupt(..., FALLING)` fires on every tip.
- The interrupt routine only sets a flag; the main loop does the counting and the decisions. This keeps the routine as short as possible.
- I wrote [`debug_sensore-arduino.ino`](debug_sensore-arduino/debug_sensore-arduino.ino) to check for false triggers on the contact line.
- This project is where I learned how hardware interrupts work.

<a id="structure"></a>
## 🔧 Project Structure

```
Rain gauge (tipping bucket) ──contact pulse──▶ Arduino (interrupt pin 3)
                                                 ├──▶ relay ──▶ irrigation controller (blocked / allowed)
                                                 └──▶ red / green status LEDs
```

<a id="files"></a>
## 📁 File Guide

| File or folder | Why open it? |
| --- | --- |
| [`contagoccie_giardino.ino`](contagoccie_giardino.ino) | Main firmware, tuned for real 24-hour cycles |
| [`contagoccie_parametri_ridotti/`](contagoccie_parametri_ridotti) | Same logic with seconds instead of days, for quick bench testing |
| [`contagioccie_v2.0/`](contagioccie_v2.0) | Alternative version of the blocking logic |
| [`debug_sensore-arduino/`](debug_sensore-arduino) | Sensor debug sketch for checking the interrupt line for spurious pulses |
| `project_poster.png` | Project poster |

<a id="setup"></a>
## 🚀 Installation and Setup

**Requirements:** Arduino IDE, an Arduino board, a tipping-bucket rain gauge, a relay module and two LEDs.

1. **Prepare:** connect the rain gauge contact between pin 3 and GND, the relay to pin 5, the red LED to pin 13 and the green LED to pin 12.
2. **Configure:** set the mm-per-tip factor in `Calcolo()` (`0.40`) to match your rain gauge.
3. **Run:** to try it on the bench, flash `contagoccie_parametri_ridotti.ino` first (it uses short times), then flash `contagoccie_giardino.ino` for real use.
4. **Verify:** tip the bucket by hand: the serial monitor (9600 baud) prints the count and the mm of rain. After 3 tips, the relay switches and the red LED turns on.

<a id="hardware"></a>
## 🧩 Hardware and Components

| Component | Quantity | Function |
| --- | ---: | --- |
| Arduino board | 1 | Controller |
| Tipping-bucket rain gauge | 1 | Rain sensor (contact pulses) |
| Relay module | 1 | Blocks / allows the irrigation |
| Red LED, green LED | 2 | Irrigation suspended / allowed |

<a id="authors"></a>
## 👤 Authors and Contributions

- **Luca Hardonk** did the whole project: idea, wiring, firmware, calibration and installation in the garden.

<a id="future"></a>
## 🔭 Future Work

- **Already done:** the version in use today runs over **Ethernet** and is connected to my smart home (that version isn't in this repository).
- **What I'd do differently:**
  - The waiting time is currently implemented with long blocking loops, so the board can't count new rain while it waits.
  - A non-blocking timer would let it keep measuring and extend the pause if it rains again.
