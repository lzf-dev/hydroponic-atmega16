# Hydroponics Controller - ATmega16

🌱 Environmental monitoring and control system for hydroponics

## Features (v2.0)

- **Sensors:** DHT22 (air), DS18B20 (water), TDS (nutrients)
- **Control:** 4-channel relay + PID temperature control with PWM
- **Logging:** EEPROM circular buffer (63 entries, ~5h at 5min intervals)
- **Debug:** UART with configurable log levels + interactive commands
- **Schematic:** ASCII art + KiCad file included

## Hardware

| Component | Interface | Pin(s) | Notes |
|-----------|-----------|--------|-------|
| DHT22 | 1-Wire | PD2 | Air temp & humidity |
| DS18B20 | 1-Wire | PD3 | Water temperature |
| TDS Meter | Analog | PA0 (ADC0) | Nutrient concentration |
| 3ch Relay | GPIO | PC0-PC2 | Pump, Light, Fan |
| Heater MOSFET | PWM | PD5 (OC1A) | PID-controlled via IRLZ44N |
| UART | TX/RX | PD1/PD0 | Serial debug output |

## Output Assignments

| Output | GPIO | Type | Function |
|--------|------|------|----------|
| K1 | PC0 | Relay | Water Pump |
| K2 | PC1 | Relay | Grow Light |
| K3 | PC2 | Relay | Exhaust Fan |
| Heater | PD5 | MOSFET PWM | Water Heater (PID)

## Build

```bash
make clean
make
make flash    # Uses avrdude with USBasp
make fuses    # Set fuses for 16MHz external crystal
```

## Fuse Settings (16MHz external crystal)

- LFUSE: 0xFF (external crystal, max startup time)
- HFUSE: 0xD9 (default, JTAG disabled)

## Wiring Notes

### DHT22
- VCC → 5V
- DATA → PD2 (with 4.7kΩ pull-up to 5V)
- GND → GND

### DS18B20
- VCC (red) → 5V
- DATA (yellow) → PD3 (with 4.7kΩ pull-up to 5V)
- GND (black) → GND

### TDS Meter
- VCC → 5V
- Signal → PA0
- GND → GND

### Relay Module (Active LOW typical)
- VCC → 5V
- IN1 → PC0 (Pump)
- IN2 → PC1 (Light)
- IN3 → PC2 (Fan)
- GND → GND

### Heater MOSFET (IRLZ44N)
```
PD5 ──[1kΩ]──┬── Gate
             │
           [10kΩ]
             │
            GND

+12V ── HEATER ── Drain
                  Source ── GND

Add 1N4007 flyback diode across heater
```

## UART Commands

Connect at 115200 baud, then press:
- `h` or `?` - Help menu
- `s` - Show status
- `d` - Dump EEPROM log
- `c` - Clear EEPROM log
- `p/l/f` - Toggle pump/light/fan
- `+/-` - Adjust water temp setpoint (±0.5°C)
- `r` - Reset PID controller

## PID Tuning

Edit `inc/config.h` or tune at runtime:
```c
#define PID_KP  10.0f   // Proportional (response speed)
#define PID_KI  0.5f    // Integral (eliminate steady-state error)
#define PID_KD  2.0f    // Derivative (dampen oscillations)
```

Start with Kp only, then add Ki, then Kd.

## Schematic

See `schematic/SCHEMATIC.txt` for ASCII art or open the KiCad file.

## Status

- [x] DHT22 driver
- [x] DS18B20 driver  
- [x] TDS/ADC reading
- [x] Relay control
- [x] UART output + commands
- [x] Control logic
- [x] EEPROM logging
- [x] PID controller
- [x] Debug output levels
