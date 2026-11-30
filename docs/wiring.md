# Wiring: IR receiver and IR transmitter (Heltec WiFi LoRa 32 V3)

Pins reserved by the board, do not use: GPIO 8-14 (SX1262), 17/18/21 (OLED), 36 (Vext), 35 (LED),
0 (PRG button), 1/37 (battery ADC), 19/20 (USB), 43/44 (UART bridge).
The LoRa radio is internal, so **nothing is wired to it, except the antenna**.
Attach the antenna before powering the board or transmitting.

| Function | GPIO |
|---|---|
| IR receiver OUT (VS1838B) | 4 |
| IR LED driver (NPN base) | 5 |
| 433 MHz RX data (optional, planned) | 6 |
| 433 MHz TX data (optional, planned) | 7 |

## IR receiver (VS1838B)

| Sensor pin | Connect to |
|---|---|
| OUT | GPIO4 |
| GND | GND |
| VCC | 3V3 |

Add a 100 nF capacitor across VCC/GND at the sensor. Pin order differs between modules, so check the
markings on yours before powering it. The output idles high and goes low on a pulse.

## IR transmitter (NPN driver)

```
5V ---[33 ohm]--- IR LED anode (long leg)
                  IR LED cathode (short leg) --- NPN collector
GPIO5 ---[~2.5k]--- NPN base
                    NPN emitter --- GND
```

- Base resistor: about 1-3 kohm. Two 5 kohm resistors in parallel (2.5 kohm) worked. 10 kohm alone is too weak
  (about 0.26 mA of base current gives short range).
- LED resistor 22-47 ohm from 5V (about 100 mA pulsed, about 50 mA average at 38 kHz). On battery, use 3V3 with about 22 ohm.
- Check the transistor pinout against its datasheet. An unmarked part may be wired E/C swapped, which gives a very weak signal.
  Typical TO-92 pinouts differ between E-B-C and C-B-E, so verify with a multimeter in diode mode.
- Use a phone camera to see the LED flash (some phone cameras have an IR filter, so test it on a TV remote first).
- Breadboard contacts matter: a loose leg caused intermittent operation during bring-up.

## Range and coverage

IR is line of sight and narrow. One LED cannot cover a room. Options: several LEDs aimed at each appliance,
or one IR node per appliance/zone, linked over LoRa.
