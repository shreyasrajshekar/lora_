# Dumb Devices, Smart Wormhole

An AI-assisted universal device integration system for **offline, non-smart hardware**.
ESP32-S3 nodes learn the infrared (IR) commands of ordinary appliances (TV, AC, projector, fan),
link to each other over **LoRa**, and run automation rules locally. An AI agent (over MCP) is only
needed at setup time, to learn commands and compile natural-language rules such as
*"when this button is pressed, turn off the fan and the projector"*. After that the nodes run
the rule with no Wi-Fi, SIM or cloud, and with the laptop closed.

> Status: hardware bring-up and the LoRa link are done. The MCP/agent layer and the rule engine are
> the next step. See [Roadmap](#roadmap).

## Repository layout

| Path | What it is |
|---|---|
| `firmware/ir-bringup/` | Small PlatformIO projects that bring up the IR hardware step by step |
| `drivelink/` | The reliable two-node LoRa link (MAC, ACK/retry, duty-cycle limiter, APC) with host tests and a bench harness |
| `docs/wiring.md` | Pin map and circuits for the IR receiver and IR transmitter |

## Hardware

| Part | Qty | Role |
|---|---|---|
| Heltec WiFi LoRa 32 V3 (ESP32-S3 + SX1262, 863-928 MHz) | 2 | Nodes; LoRa radio is on the board |
| VS1838B IR receiver | 1 | Learn commands from remotes |
| IR LED + NPN transistor + resistors | 1 | Send commands to appliances |
| 433 MHz RF TX/RX modules | 1 each | Optional, later (RF doorbells/remotes) |
| Laptop | 1 | MCP server, AI agent, media-control agent |

Note: the ESP32-S3 has **BLE only, no classic Bluetooth**.

## Architecture

```
Remote button --IR--> Node A (VS1838B) --LoRa "IR SEND 3"--> Node B (IR LED) --IR--> appliance
                      | holds the rule                        | holds the learned code in slot 3
                      +-- laptop on USB (setup only)          +-- runs with the laptop closed
```

- Learned IR codes live on the node that will send them; rules reference a slot number, not a waveform.
- Commands travel as short messages (max 46 bytes) over the DriveLink reliable link.
- The AI agent is a *compiler at setup time*, not a runtime dependency.

## IR bring-up (firmware/ir-bringup)

Run in order. Each folder is a standalone PlatformIO project (`pio run -t upload`).

| Step | Project | Verifies |
|---|---|---|
| 1 | `01_board_check` | Board, USB serial, LED, OLED |
| 2 | `02_ir_rx_dump` | Receiver wiring; prints decoded frames and raw timings (tested with a Sony TV remote) |
| 3 | `03_ir_tx_replay` | IR LED circuit; sends Sony power code at boot+3 s and on the PRG button |
| 3b | `03b_ir_tx_diag` | Slow blink on the LED pin, to debug the driver circuit with a phone camera |

Verified: IR receive decodes a Sony 12-bit remote cleanly (power = `0xA90`); IR transmit toggles the TV.
Sony remotes repeat each frame 3+ times per press, so the receiver reports each button several times.

## DriveLink (drivelink/)

A transport-independent link protocol, first transport LoRa between two Heltec V3 boards. It provides
a non-blocking MAC (priority queue, listen-before-talk, duty-cycle limiter, power control), acknowledged
and de-duplicated messages, and a serial/OLED status view. On the bench: 190/200 messages delivered under
simultaneous bidirectional bursts, 100% at a pair every 0.5 s, 0 duplicates. See `drivelink/README.md`,
`drivelink/docs/protocol-v0.2.md` and `drivelink/docs/bench-p16-reliability.md`.

Regulatory: the RF settings are for the 865-868 MHz band with a 0 dBm conducted power ceiling and a duty-cycle
budget enforced at compile time. Read `drivelink/docs/rf-regulatory-notes.md` before transmitting outdoors.
Never connect an antenna-less board to power with TX enabled.

## Roadmap

1. IR-over-LoRa layer on top of DriveLink: `IR LEARN`, `IR SAVED`, `IR SEND <slot>` messages; codes stored in flash.
2. Rule storage on nodes (trigger fingerprint -> destination node -> action slot), with a two-matching-repeats
   filter before firing.
3. Laptop side: MCP server with tools such as `capture_signal`, `replay_signal`, `create_rule`, `deploy_rule`.
4. Media-control agent (pause/play on the laptop) as an additional action type.
5. Optional: 433 MHz capture/replay, relay output, buzzer alerts.

## Build notes

- Python 3.10 and PlatformIO (`pip install platformio`).
- Per-project `platformio.ini` files leave the serial port unset, so PlatformIO auto-detects it.
  With several boards plugged in, pass `--upload-port COMx`.
- The Heltec V3 pin map (radio, OLED, Vext, LED, PRG) is in `drivelink/include/hardware/board_config.h`;
  the IR pins used here (GPIO4 RX, GPIO5 TX) do not collide with it.
