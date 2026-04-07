# Bare Metal Real-Time System (C)

Interrupt-driven real-time data acquisition and control system implemented in C (bare-metal style).

This project demonstrates core embedded firmware concepts without relying on a full RTOS, including deterministic timing, interrupt-driven design, and direct hardware interaction.

---

## 🚀 Overview

The system implements a real-time pipeline for:

- **ADC data acquisition**
- **Buffered processing**
- **DAC signal output (via audio interface)**

It operates using a **high-frequency hardware timer interrupt**, ensuring deterministic and low-latency behavior.

---

## ⚙️ Key Features

- High-frequency **timer interrupt (ISR)**
- Interrupt-driven **data acquisition pipeline**
- Real-time **buffered data exchange**
- Deterministic **signal output control**
- Direct **hardware interaction (ADC / DAC)**
- Optimized for **timing-critical execution**

---

## 🧠 Architecture
[ Timer Interrupt (ISR) ]  
↓  
Trigger ADC read  
↓  
Store data in buffer  
↓  
Main Processing Loop  
↓  
Read buffered data  
↓  
Process / transform  
↓  
Output via DAC (audio)  

---

## 🔧 Core Concepts Demonstrated

### Interrupt Handling (ISR)
- High-frequency timer used to simulate real-time scheduler
- ISR executes critical acquisition logic
- Minimal latency and deterministic execution

### Real-Time Constraints
- Manual control of timing via hardware timer
- Avoidance of blocking operations
- Predictable execution flow

### Buffering & Data Flow
- Producer (ISR) → Consumer (main loop) model
- Lock-free / minimal-overhead data exchange

### Hardware Interaction
- ADC sampling (external input)
- DAC output via audio interface
- Direct control over hardware timing

---

## 📌 Why This Project Matters

Although implemented in a DOS environment, this system closely resembles:

- **Bare-metal embedded firmware**
- **RTOS-based systems (conceptually)**

Key parallels:

| This Project              | Embedded Equivalent        |
|--------------------------|--------------------------|
| Timer ISR                | RTOS scheduler tick      |
| Main loop                | Task execution           |
| Buffering                | Queues / IPC             |
| Deterministic timing     | Real-time constraints    |
| Direct hardware control  | MCU peripheral access    |

---

## 🛠️ Technologies

- C (low-level, system programming)
- Interrupts (ISR)
- Hardware timer control
- ADC / DAC interaction
- MS-DOS environment (bare-metal-like constraints)

---

## 📂 Project Structure
/timer - Timer interrupt handling logic  
/camera - Hardware control example (external device)

---

## ▶️ How It Works

1. Timer is configured to run at maximum possible frequency  
2. ISR is triggered on each tick  
3. ISR:
   - initiates ADC read  
   - retrieves data  
   - pushes it into buffer  
4. Main loop:
   - reads buffered data  
   - processes it  
   - outputs via DAC  

---

## 🎯 Key Takeaways

This project demonstrates:

- Strong understanding of **real-time systems**
- Experience with **interrupt-driven design**
- Ability to build **deterministic pipelines**
- Practical knowledge of **hardware interaction**

---

## 👤 Author

Vitalii Reshetiuk  
Senior C/C++ Systems Engineer  

- https://github.com/revitalyr
- https://www.linkedin.com/in/vitalii-reshetiuk/

---

## ⚠️ Notes

This is a legacy project modernized for demonstration purposes.  
It is intended to showcase **core embedded and real-time engineering principles**, not production-ready firmware.

---
