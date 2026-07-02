# Flashing Guide: Meshtastic on ESP32-WROOM-32D + LX1278

This guide walks you through building, flashing, and testing this custom
Meshtastic port on a generic **ESP32-WROOM-32D** board paired with an
**LX1278 LoRa module** (a common SX1278 clone). No display and no GPS are
required — this build targets a minimal, headless node configured entirely
from the Meshtastic mobile app over Bluetooth.

This repository is based on **Meshtastic firmware v2.7.26** (see
`APP_VERSION` in [`platformio.ini`](platformio.ini)). Make sure the
Meshtastic mobile app you pair with is a reasonably recent release —
large version gaps between firmware and app can cause connection or
protocol issues.

## Hardware

| Component | Notes |
|-----------|-------|
| ESP32-WROOM-32D dev board | Any generic board exposing the pins below |
| LX1278 LoRa module | SX1278-based; 433/868/915 MHz variants depending on region |
| USB cable | Must support data, not charge-only |
| Antenna | **Always attach the antenna before powering the LX1278** — transmitting without one can damage the module |

## Prerequisites

- ESP32-WROOM-32D wired to the LX1278 as described below
- ESP32 connected to your PC via USB
- [PlatformIO Core](https://platformio.org/install/cli) installed (this guide assumes `~/.platformio/penv/bin/pio`)
- **Meshtastic** app installed on your phone ([Android](https://play.google.com/store/apps/details?id=com.geeksville.mesh) / [iOS](https://apps.apple.com/us/app/meshtastic/id1586432531))

## Wiring

| ESP32 Pin | LX1278 Pin |
|-----------|------------|
| GPIO5     | SCK        |
| GPIO19    | MISO       |
| GPIO27    | MOSI       |
| GPIO18    | NSS / CS   |
| GPIO14    | RESET      |
| GPIO26    | DIO0       |
| **3.3V**  | VCC        |
| GND       | GND        |

> DIO1–DIO5 on the LX1278 are not used by this build and can stay unconnected.
>
> The LX1278 is a **3.3V-only** module — powering it from the ESP32's 5V pin
> will damage it.

These pin assignments live in [`firmware/custom_esp32/variant.h`](firmware/custom_esp32/variant.h),
which builds on Meshtastic's generic `DIY_V1` hardware profile with the
screen and GPS features disabled.

---

## Step 1 — Build the firmware

From the repository root:

```bash
cd ~/all-teo/meshtastic_ESP-32
~/.platformio/penv/bin/pio run -e custom_esp32_noscreen
```

A successful build ends with:

```
[SUCCESS] Took X.XX seconds
```

If you hit library errors (RadioLib, nanopb, etc.), see **Troubleshooting** below.

---

## Step 2 — Erase the flash

Recommended before the first flash, to clear out any leftover firmware/config:

```bash
~/.platformio/penv/bin/pio run -e custom_esp32_noscreen --target erase
```

---

## Step 3 — Flash the firmware

```bash
~/.platformio/penv/bin/pio run -e custom_esp32_noscreen --target upload
```

If the port isn't auto-detected, find it and pass it explicitly:

```bash
# List candidate serial ports
ls /dev/ttyUSB* /dev/ttyACM*

# Flash with an explicit port
~/.platformio/penv/bin/pio run -e custom_esp32_noscreen --target upload --upload-port /dev/ttyUSB0
```

---

## Step 4 — Check the boot log over serial

Open the serial monitor to confirm the board boots correctly:

```bash
~/.platformio/penv/bin/pio device monitor -b 115200
```

You should see something like this within the first few seconds:

```
//\ E S H T /\ S T / C
INFO  | Meshtastic firmware version 2.7.26.0
INFO  | S:B:...
INFO  | No I2C devices found
INFO  | SPI.begin(SCK=5, MISO=19, MOSI=27, NSS=18)
INFO  | RF95 init success          ← confirms the LX1278 was detected
INFO  | LoRA bitrate = X bytes / sec
```

> If you see `No RF95 radio` instead of `RF95 init success`, double-check
> the SPI wiring and the RESET/DIO0 pins.

Exit the monitor with `Ctrl+C`.

---

## Step 5 — Pair with the Meshtastic app

1. Enable Bluetooth on your phone.
2. Open the Meshtastic app.
3. Tap `+` to add a device — you should see `Meshtastic_XXXX` appear.
4. Connect to it.

### Recommended minimal configuration

Once connected, go to **Settings → Radio → LoRa**:

| Field   | Value |
|---------|-------|
| Region  | Match your local regulations (e.g. **US**, **EU_868**, **ANZ**) |
| Preset  | Long Fast (good range, moderate speed — a safe default) |

Save; the device will reboot automatically to apply the settings.

> Picking the wrong region can put the LX1278 outside its legal/certified
> frequency band. Set this to whatever ISM band applies in your country
> before transmitting.

---

## Step 6 — Verify the radio is transmitting

### Option A — Single device
In the app, go to **Settings → Radio → LoRa → Send Test Packet**.
The serial monitor should show `TX` followed by `TX done`.

### Option B — Two devices
With a second Meshtastic node nearby (another ESP32 build or any
compatible hardware), the app's main screen will list detected nodes.

### Option C — Serial monitor
```bash
~/.platformio/penv/bin/pio device monitor -b 115200
```
Any transmission or reception is logged here in real time.

---

## Troubleshooting

### ESP32 doesn't show up as a USB serial port
- On Linux you may need dialout permissions: `sudo usermod -a -G dialout $USER` (log out/in to apply)
- Make sure the USB cable supports data, not just charging

### Build error: `RadioLib` not found or wrong version
Edit `platformio.ini` and point RadioLib at Meshtastic's fork:
```ini
https://github.com/meshtastic/RadioLib/archive/refs/heads/meshtastic.zip
```

### Build error: `pb.h` not found
In `platformio.ini`, replace:
```ini
nanopb/Nanopb @ ~0.4.8
```
with:
```ini
https://github.com/nanopb/nanopb/archive/0.4.8.zip
```

### `No RF95 radio` in the boot log
1. Re-check the SPI wiring, especially NSS (GPIO18) and SCK (GPIO5)
2. Confirm the LX1278 is powered from **3.3V**, not 5V
3. Make sure an antenna is attached to the LX1278 before transmitting

### Device doesn't show up over Bluetooth
- Wait 10–15 seconds after boot
- If it still doesn't appear, power-cycle the ESP32 (EN button or unplug/replug)
- If a previous pairing failed, "forget" the device in your phone's Bluetooth settings and in the app before retrying
