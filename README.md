# Vertebral Axial Decompression Camera

Real-time control system for a **vertebral axial decompression (VAD) camera** — medical device for non-surgical treatment of intervertebral disc herniation and chronic back pain through controlled spinal decompression.

**Reference**: [Medprom MPP-0002220](http://medprom.ru/medprom/mpp_0002220)

## Overview

This embedded system provides precise real-time control for a medical decompression camera (traction table). The system manages:

- **Motorized positioning** — Controlled traction and positioning of the patient
- **Force/pressure monitoring** — Real-time sensor feedback for safety limits
- **Treatment timing** — Precise duration control for decompression cycles
- **State-machine control** — Automated treatment protocols via finite state machine
- **Safety interlocks** — Emergency stop and sensor-based safety checks

## System Architecture

```
┌─────────────────────────────────────────────────────────────────────────────┐
│                    Vertebral Axial Decompression System                      │
│                         (MPP-0002220 Platform)                             │
├───────────────────────────────┬─────────────────────────────────────────────┤
│      Real-Time Scheduler      │          Treatment Control Module           │
│  ┌─────────────────────────┐  │   ┌─────────────────────────────────────┐  │
│  │     clsTimeServ         │  │   │        clsCamPanel                  │  │
│  │   (Treatment Scheduler) │◄─┼───┤      (Control Panel UI)             │  │
│  │                         │  │   │  • Traction positioning             │  │
│  │  • Cycle timing         │  │   │  • Force display                    │  │
│  │  • Phase control        │  │   │  • Session timer                    │  │
│  │  • Emergency timing     │  │   │  • Safety indicators                │  │
│  └─────────────────────────┘  │   └─────────────────┬───────────────────┘  │
│           │                   │                     │                      │
│  ┌────────▼────────┐         │   ┌─────────────────▼─────────────────┐  │
│  │   clsTmrSR      │         │   │        clsFinitAuto                 │  │
│  │ (Treatment      │         │   │     (Treatment State Machine)       │  │
│  │   Timers)       │         │   │                                     │  │
│  └─────────────────┘         │   │  States: IDLE → APPROACH → HOLD   │  │
│                              │   │          → RELEASE → IDLE         │  │
│  ┌─────────────────┐         │   └─────────────────────────────────────┘  │
│  │     clsISR      │         │   ┌─────────────────────────────────────┐  │
│  │ (Hardware       │         │   │        clsB_SENSOR                  │  │
│  │  Interrupts)    │         │   │    (Force/Position Sensors)         │  │
│  └─────────────────┘         │   │  • Traction force                     │  │
│                              │   │  • Position limits                    │  │
│                              │   │  • Safety interlocks                  │  │
│                              │   └─────────────────────────────────────┘  │
│                              │   ┌─────────────────────────────────────┐  │
│                              │   │        clsGauge2                    │  │
│                              │   │   (Real-time Gauges)                │  │
│                              │   │  • Force indicator (kg/N)           │  │
│                              │   │  • Position display (mm)            │  │
│                              │   │  • Session progress                 │  │
│                              │   └─────────────────────────────────────┘  │
└──────────────────────────────┴─────────────────────────────────────────────┘
```

## Technology Stack

| Component | Specification |
|-----------|---------------|
| Language | C++ (pre-C++98) |
| Platform | MS-DOS / x86 bare-metal |
| Build System | Borland/Turbo C++ (`.MAK`, `.PRJ`) |
| Target Hardware | 386/486/Pentium embedded controller |
| Real-time Model | Interrupt-driven with hardware timer |
| Encoding | CP866 (Russian comments) |

## Module Structure

### Real-Time Scheduler (`timer/`)

Manages treatment timing, phase transitions, and emergency protocols.

| Class | Purpose | Key Functions |
|-------|---------|---------------|
| `clsTimeServ` | Main scheduler service | `Service()`, `CheckIn()`, `CheckOut()`, `RePlan()` |
| `clsTmrSR` | Treatment phase timers | Callback registration for state transitions |
| `clsTmrEvent` | Timer event management | Event dispatching |
| `clsISR` | Hardware interrupt handler | `RealStart()`, `RealStop()`, `ClearInterrupt()` |

**Timer Types for Treatment Cycles**:
```cpp
enum eTmrStyle {
    TS_RELATIVE,    // Relative phase timing (approach, hold, release)
    TS_ABSOLUTE,    // Absolute session time limit
    TS_CYCLIC,      // Cyclic decompression rhythm
    TS_UNKNOWN,     // Invalid timer
    BUSY            // Timer active status
};
```

### Treatment Control (`camera/`)

Camera = medical positioning/decompression unit (historical naming from prototype hardware).

| Class | Purpose | Medical Function |
|-------|---------|------------------|
| `clsCamPanel` | Main control panel UI | Operator interface for treatment setup |
| `clsFinitAuto` | Finite state machine | Treatment protocol automation |
| `clsB_SENSOR` | Safety sensors | Force limiting, position monitoring |
| `clsGauge2` | Status displays | Force/position real-time gauges |

**Treatment State Machine** (`clsFinitAuto`):
- **IDLE** — System ready, patient positioning
- **APPROACH** — Gradual traction application
- **HOLD** — Sustained decompression phase
- **RELEASE** — Controlled release of traction
- **COMPLETE** — Session end, patient release

## File Organization

```
bare-metal-real-time-system/
├── README.md                      # This documentation
├── timer/                         # Real-time scheduler
│   ├── TMR_SERV.HPP/.CPP/.INL    # Core timer service
│   ├── TMR.HPP/.CPP              # Timer classes
│   ├── TMR_EV.HPP/.CPP           # Timer events
│   ├── TMR_SR.HPP/.CPP           # Service request objects
│   ├── LS_SUPP.C                 # Low-level hardware support
│   ├── LS_DATA.H                 | Data structures
│   ├── HARD_DEF.H                # Hardware definitions
│   └── T_*.CPP                   # Unit tests
├── camera/                        # Treatment control
│   ├── 2CAM.CPP                  # Main 2-camera application
│   ├── CAM_PAN.HPP/.CPP          # Camera (positioning) control
│   ├── FIN_AUTO.HPP/.CPP/.INL    # Finite state machine
│   ├── B_SENSOR.HPP/.CPP/.INL    # Boundary/safety sensors
│   ├── GAUGE_2.HPP/.CPP/.INL     # Status gauges
│   └── T_*.CPP                   # Unit tests
└── docs/                          # Interactive documentation (optional)
    ├── index.html
    ├── mermaid-height-util.js
    └── README.md
```

## Treatment Protocol Flow

```
┌──────────┐    ┌──────────┐    ┌──────────┐    ┌──────────┐    ┌──────────┐
│   IDLE   │───▶│ APPROACH │───▶│   HOLD   │───▶│ RELEASE  │───▶│ COMPLETE │
│          │    │          │    │          │    │          │    │          │
│ Patient  │    │ Gradual  │    │ Sustained│    │ Gradual  │    │ Session  │
│ setup    │    │ traction │    │ decomp.  │    │ release  │    │ end      │
└──────────┘    └──────────┘    └────┬─────┘    └──────────┘    └──────────┘
                                     │
                              ┌──────┴──────┐
                              │  TS_CYCLIC  │
                              │   (repeat)  │
                              └─────────────┘
```

## Safety Features

- **Force Limiting** — `clsB_SENSOR` monitors traction force with emergency shutdown
- **Position Bounds** — Hardware limits prevent over-travel
- **Emergency Timer** — Watchdog timers for stuck states
- **State Validation** — `clsFinitAuto` validates all state transitions
- **Debug Assertions** — `__DEBUG` builds include fatal error checks

## Building

### Requirements
- Borland/Turbo C++ 3.0/4.5 or compatible
- DOS-compatible build environment
- Target: 386+ x86 with hardware timer

### Build Commands
```batch
:: Timer service library
cd timer
make -f TMR.MAK

:: Main camera application
cd ..\camera
make -f 2CAM.MAK
make -f T_PAN.MAK
```

### Project Files
| File | Purpose |
|------|---------|
| `TMR.PRJ` | Timer service library |
| `2CAM.PRJ` | Main 2-camera application |
| `T_PAN.PRJ` | Pan/tilt (positioning) tests |
| `T_FIN_AU.PRJ` | FinitAuto (state machine) tests |

## Hardware Interface

```cpp
// From HARD_DEF.H - hardware port definitions
// Timer interrupt controller
// ADC for force sensors
// Motor control outputs
// Safety interlock inputs
```

## Documentation

For interactive technical documentation with architecture diagrams, see `docs/index.html`.

## Original Metadata

- **Product**: Камера зональной декомпрессии (Vertebral Axial Decompression Camera)
- **Registration**: МПП-0002220 (Medprom)
- **Copyright**: (c) T & R (WA), 1997
- **Original Comments**: Russian (CP866 encoding)

## Notes

- Uses pre-standard C++ with custom `cls*` class framework
- `ABSTRACT` macro denotes pure virtual functions
- `.INL` files contain inline method implementations
- Heavy use of `clsVectPA` (vector with pre-allocation)
- `__DEBUG` conditional compilation for development builds
