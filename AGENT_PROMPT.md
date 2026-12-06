# Prompt for an AI coding agent

Copy everything below the line into an AI coding agent (Claude Code, Cursor, or similar) opened in this repo. Fill in the bracketed parts first.

---

I'm building a Keepsake Radio: a small wooden radio where each station is a recording of someone I love, mixed over their favorite song. Turning the tuning knob drifts through static between stations, like an old AM radio. The hardware is built and the starter code in `firmware/keepsake_radio_test` works on it. Help me build the finished firmware and the audio prep. I'm new to electronics and programming, so explain each step and tell me exactly what to do with my hands when something physical is needed.

**Hardware (already wired and tested):**
- ESP32-S3 dev board, N16R8, YD-ESP32-S3 type. The IN-OUT pads are bridged so the 5V pin is powered.
- MAX98357A I2S amp: BCLK GPIO 5, LRC GPIO 6, DIN GPIO 7, powered from 5V. 40mm 4Ω speaker.
- HW-125 microSD module on SPI: CS 10, MOSI 11, SCK 12, MISO 13, powered from 5V. FAT32 card.
- Knobs: **volume wiper on GPIO 2, tuning wiper on GPIO 1**, both 10K linear pots between 3V3 and GND. Readings are 0–4095.
- The volume pot's built-in click switch cuts the 5V power line, so "off" means fully off. There's no software power control.
- Arduino-ESP32 core 3.x or later, using `ESP_I2S.h` and `SD.h`. No WiFi or Bluetooth.

**What the finished firmware should do:**
1. Read every WAV in `/stations` on the SD card, in filename order (`01.wav`, `02.wav`, …). All are 16-bit PCM, mono, 22050 Hz. Parse the WAV chunks properly; don't assume a 44-byte header.
2. Spread the stations evenly across the tuning knob's range, with a band of static between each one. Near the edge of a station, fade between the station and the static, so tuning in feels like a real radio. Smooth the knob readings so the station doesn't flicker at a boundary.
3. Each station loops. Stations keep their place, so tuning away and back resumes where it left off instead of restarting.
4. The volume knob uses a perceptual (squared) curve with a small dead zone at the bottom.
5. On power-up, play a short "warming up" crackle, then whatever station the knob is on.
6. If the SD card is missing or `/stations` is empty, play a gentle repeating tone instead of silence, and print the reason to serial.
7. Keep printing knob readings and the current station to serial at 115200 baud for debugging.

**Audio prep (a script I can run on my computer):**
- Input: a folder per person containing a voice recording and a song.
- Output: `/stations/NN.wav`. The voice is clear and in front; the song starts quiet, ducks under the voice, and swells after it ends; everything is loudness-normalized; about 60–90 seconds per station; converted to 16-bit mono 22050 Hz.
- Use ffmpeg. Tell me how to install it.

**Also:**
- A printable dial ring with the station names placed at the right angles for the tuning knob's rotation (about 300°).
- Update the README with how to load the finished firmware and fill the SD card.

**Rules:**
- My station names and recordings are private. Never commit audio files or a station list to git. Add `stations/` and `*.wav` to `.gitignore`.
- Keep the code small and readable. Change the starter code rather than rewriting it from scratch.
- Before changing pins or wiring, ask me. The hardware is already soldered.

My stations, in order: [Name 1, Name 2, …]
