# Keepsake Radio

A small wooden radio where every "station" is a recording of someone you love. Turn the tuning knob and you drift through static into a voice, then back into static and on to the next one.

This repo is the **starter code**: a bench-test program that proves the hardware works. It beeps on power-up, reads both knobs, mounts the SD card, and plays two test stations with static between them. The finished firmware, with one station per person, is yours to build. [`AGENT_PROMPT.md`](AGENT_PROMPT.md) is a ready-made prompt you can give an AI coding agent to do that with you.

## Hardware

| Part | Notes |
|---|---|
| ESP32-S3 dev board, N16R8 (YD-ESP32-S3 type, two USB-C ports) | See "Board gotchas" below |
| MAX98357A I2S amp module + 40mm 4Ω speaker | The kit's 5-wire cable plugs into the amp |
| HW-125 microSD module (SPI) | Has an AMS1117 regulator, so VCC goes to 5V |
| 2 × B10K potentiometer with on/off switch | Volume + power, and tuning |
| microSD card, 32GB or smaller, FAT32 | |
| USB power bank, USB-C panel-mount cable, USB-A to USB-C cord | Battery, charging jack, and the cord the power switch is spliced into |

## Wiring

| From | To ESP32 pin |
|---|---|
| Volume pot middle lug | GPIO 2 |
| Tuning pot middle lug | GPIO 1 |
| Pot outer lugs (bridged between the two pots) | 3V3 and GND |
| Amp DIN / LRC / BCLK | GPIO 7 / 6 / 5 |
| Amp V / G | 5V / GND |
| SD CS / MOSI / SCK / MISO | GPIO 10 / 11 / 12 / 13 |
| SD VCC / GND | 5V / GND |
| Power cord's red wire | Through the volume pot's switch lugs |

## Board gotchas

These cost me hours. They're common to the YD-ESP32-S3 style clone boards:

- **The 5V pin is input-only until you bridge the `IN-OUT` solder pads** on the top of the board. Without that, the amp and SD module get no power: no sound, and the SD card fails to mount. The knobs still work because they run on 3V3, which makes it look like a wiring problem.
- **The board won't power from a USB-C to USB-C charger.** Use a USB-A to USB-C cable, or a computer.
- **Many charging cables are power-only.** If the board lights up but your computer never sees it, use a data cable.
- **If uploading fails with "No serial data received",** hold BOOT, press and release RST, release BOOT, then upload again. Press RST afterwards to run the program.

## Load the starter code

1. Install the [Arduino IDE](https://www.arduino.cc/en/software), or `arduino-cli`.
2. Add the ESP32 boards package (Espressif's `esp32`, version 3.x or later).
3. Board settings: **ESP32S3 Dev Module**, **USB CDC On Boot: Enabled**, **Flash Size: 16MB**.
4. Open `firmware/keepsake_radio_test/keepsake_radio_test.ino` and upload it.

With `arduino-cli`:

```sh
arduino-cli compile --fqbn "esp32:esp32:esp32s3:CDCOnBoot=cdc,FlashSize=16M" firmware/keepsake_radio_test
arduino-cli upload  --fqbn "esp32:esp32:esp32s3:CDCOnBoot=cdc,FlashSize=16M" -p <your port> firmware/keepsake_radio_test
```

## SD card

Format the card FAT32 and copy two files to its root:

- `st1.wav` and `st2.wav`: 16-bit PCM, mono, 22050 Hz.

On a Mac, `tools/make_test_audio.sh` makes both from spoken text. Any WAV in that format works.

Open the serial monitor at 115200 baud. Every half second it prints the knob readings, which station is playing, and whether the SD card mounted.

## Test it

- **A beep on power-up** means the amp and speaker work.
- **Tuning knob left:** station 1. **Middle:** static. **Right:** station 2.
- **Volume knob** scales the sound.

## License

MIT. See [LICENSE](LICENSE).
