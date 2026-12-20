# Galvanic Skin Response Stress Monitor

**Skin-conductance measurement with baseline learning, tonic/phasic decomposition and an SCR-rate arousal index.**

[![Compile firmware](https://github.com/GSKverse/bme-06-gsr-stress-monitor/actions/workflows/compile.yml/badge.svg)](https://github.com/GSKverse/bme-06-gsr-stress-monitor/actions/workflows/compile.yml) ![Biomedical](https://img.shields.io/badge/Biomedical-project-b91c1c) ![Arduino](https://img.shields.io/badge/-Arduino-00979D) ![C++](https://img.shields.io/badge/-C%2B%2B-00599C) ![EDA](https://img.shields.io/badge/-EDA-b91c1c) ![License: MIT](https://img.shields.io/badge/license-MIT-green)

![System architecture](docs/architecture.svg)

## Overview

Electrodermal activity (EDA) reflects sweat-gland activity driven by the sympathetic nervous system.
It is one of the signals used in arousal and stress research. The firmware converts the Grove GSR
reading to **skin conductance in µS**, learns a **60 s resting baseline**, then splits the signal into
the slow **tonic level** and fast **phasic skin-conductance responses (SCRs)**. The number of SCRs per
minute plus the tonic rise form a 0–100 arousal index shown on an RGB LED.

### Key features

- ADC → skin resistance → conductance (µS)
- 60 s baseline learning phase (blue LED)
- Tonic level via 10 s time-constant low-pass
- Phasic SCR detection (trough-to-peak > 0.05 µS)
- SCRs/min + tonic rise → arousal index
- RGB LED: green / amber / red

## Signals

![Animated signal view](docs/signals.svg)

## How it works

Seeed's Grove GSR conversion gives skin resistance from the ADC reading *v*:

$$R_{skin} = \frac{(1024 + 2v)\cdot 10\,000}{512 - v}\ \Omega, \qquad G = \frac{10^6}{R_{skin}}\ \mu S$$

EDA has two components: **tonic** (slowly varying level, seconds to minutes) and **phasic**
(SCRs that rise within 1–3 s after a stimulus). Counting SCRs is more robust to individual
differences in absolute conductance than the raw level is.

## Hardware

### Bill of materials

| Qty | Component | Purpose |
|---|---|---|
| 1 | Arduino Uno | Controller |
| 1 | Grove GSR sensor + finger straps | EDA front-end |
| 1 | Common-cathode RGB LED + 3× 220 Ω | Indicator |

### Wiring

![Wiring diagram](docs/wiring.svg)

<details><summary>Pin map</summary>

| Arduino pin | Module | Module pin |
|---|---|---|
| `5V` | Grove GSR | VCC |
| `GND` | Grove GSR | GND |
| `A0` | Grove GSR | SIG |
| `D9` | RGB LED | R |
| `D10` | RGB LED | G |
| `D11` | RGB LED | B |
| `GND` | RGB LED | Cathode |

</details>

## Firmware


| Sketch | Target | Build size (avr-gcc -Os) |
|---|---|---|
| [`firmware/gsr_stress/gsr_stress.ino`](firmware/gsr_stress/gsr_stress.ino) | Arduino Uno (ATmega328P) | flash 6090 B (19%), RAM 307 B (15%) |

**Build**

```bash
arduino-cli core install arduino:avr
arduino-cli compile --fqbn arduino:avr:uno firmware/gsr_stress
```

Every push is compiled automatically by GitHub Actions ([`compile.yml`](.github/workflows/compile.yml)).

### Serial output (115200 baud)

```text
time_ms,sc_us,tonic_us,scr_per_min,index
75100,4.821,4.602,5,48
```

## Verification plan

| Test | Method | Pass criterion |
|---|---|---|
| Startle response | Unexpected sound after baseline | SCR detected within 1–3 s |
| Resting | 5 min quiet breathing | Index stays green |
| Electrode contact | Loosen strap | Flag implausible values (< 0.1 µS) |

## Safety & limitations

**Not a medical device.** This is an educational prototype. It has not been validated against clinical standards (e.g., IEC 60601, ISO 80601) and must not be used for diagnosis, monitoring or treatment decisions. EDA is affected by temperature, hydration and many non-stress factors; this index is not a measure of mental health.

## Roadmap

- [ ] cvxEDA-style decomposition offline in Python
- [ ] Add PPG for multi-signal arousal estimation

## Repository layout

```text
.github/workflows/compile.yml
.gitignore
LICENSE
README.md
docs/architecture.svg
docs/signals.svg
docs/wiring.svg
firmware/gsr_stress/gsr_stress.ino
```

---

**BME-06 · Biomedical Electronics** — ⬅️ Previous: [EMG Muscle Monitor & Myoelectric Gripper](https://github.com/GSKverse/bme-05-emg-myoelectric-gripper) · 🏠 [All projects](https://github.com/GSKverse) · Next: [Smart Medication Dispenser with Adherence Logging](https://github.com/GSKverse/bme-07-smart-pill-dispenser) ➡️


<sub>© 2026 Gudipudi Sravan Kumar · MIT License</sub>
