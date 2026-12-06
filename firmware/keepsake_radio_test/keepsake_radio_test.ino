// Keepsake Radio bench test (starter code).
// Beeps on boot (speaker check), mounts the SD card, then acts like a tiny radio:
// tuning knob left = st1.wav, middle = static, right = st2.wav; volume knob scales the sound.
// Prints knob readings and SD status every half second on both USB ports.

#include <SD.h>
#include <SPI.h>
#include <ESP_I2S.h>

const int PIN_TUNE = 1, PIN_VOL = 2;
const int PIN_BCLK = 5, PIN_LRC = 6, PIN_DIN = 7;
const int PIN_CS = 10, PIN_MOSI = 11, PIN_SCK = 12, PIN_MISO = 13;
const int RATE = 22050;
const int FRAMES = 256;

I2SClass i2s;
File station[2];
uint32_t dataStart[2], dataLen[2];
bool sdOk = false;
int16_t out[FRAMES * 2];

void logln(const String &msg) { Serial.println(msg); Serial0.println(msg); }

bool openWav(int i, const char *path) {
  File f = SD.open(path);
  if (!f) { logln(String("missing ") + path); return false; }
  uint8_t h[12];
  if (f.read(h, 12) != 12 || memcmp(h, "RIFF", 4) || memcmp(h + 8, "WAVE", 4)) { logln(String("not a WAV: ") + path); return false; }
  while (f.available() >= 8) {
    uint8_t c[8];
    f.read(c, 8);
    uint32_t size = c[4] | (c[5] << 8) | (c[6] << 16) | ((uint32_t)c[7] << 24);
    if (!memcmp(c, "data", 4)) {
      if (size < 2) { logln(String("empty audio in ") + path); return false; }
      dataStart[i] = f.position();
      dataLen[i] = size;
      station[i] = f;
      logln(String("opened ") + path + " (" + size / 2 / RATE + " s)");
      return true;
    }
    f.seek(f.position() + size + (size & 1));
  }
  logln(String("no audio data in ") + path);
  return false;
}

// Fills buf with n mono samples from station i, looping at the end of the file.
void readStation(int i, int16_t *buf, int n) {
  int got = 0;
  while (got < n) {
    uint32_t left = dataStart[i] + dataLen[i] - station[i].position();
    if (left < 2) { station[i].seek(dataStart[i]); continue; }
    int want = min((uint32_t)(n - got) * 2, left);
    int read = station[i].read((uint8_t *)(buf + got), want);
    if (read <= 0) { memset(buf + got, 0, (n - got) * 2); return; }  // card error: play silence, don't hang
    got += read / 2;
  }
}

void beep() {
  for (int k = 0; k < RATE / 2 / FRAMES; k++) {
    for (int j = 0; j < FRAMES; j++) {
      int16_t s = 6000 * sin(2 * PI * 440 * (k * FRAMES + j) / RATE);
      out[2 * j] = out[2 * j + 1] = s;
    }
    i2s.write((uint8_t *)out, sizeof(out));
  }
}

int smooth(int pin, float &avg) {
  avg = avg * 0.8f + analogRead(pin) * 0.2f;
  return (int)avg;
}

void setup() {
  Serial.begin(115200);
  Serial0.begin(115200);
  delay(1500);
  logln("\n=== Keepsake Radio bench test ===");

  i2s.setPins(PIN_BCLK, PIN_LRC, PIN_DIN);
  if (!i2s.begin(I2S_MODE_STD, RATE, I2S_DATA_BIT_WIDTH_16BIT, I2S_SLOT_MODE_STEREO)) logln("AMP: I2S start FAILED");
  else { logln("AMP: playing test beep"); beep(); }

  SPI.begin(PIN_SCK, PIN_MISO, PIN_MOSI, PIN_CS);
  sdOk = SD.begin(PIN_CS, SPI, 4000000);
  if (!sdOk) logln("SD: FAILED to mount (check SD wires and that the card is pushed in)");
  else {
    logln(String("SD: OK, card size ") + (uint32_t)(SD.cardSize() / (1024 * 1024)) + " MB");
    sdOk = openWav(0, "/st1.wav") & openWav(1, "/st2.wav");
  }
}

void loop() {
  static float tuneAvg = 0, volAvg = 0;
  static uint32_t lastLog = 0;
  static int16_t mono[FRAMES];

  int tune = smooth(PIN_TUNE, tuneAvg);
  int vol = smooth(PIN_VOL, volAvg);
  int which = tune < 1365 ? 0 : tune > 2730 ? 1 : -1;
  float gain = (vol / 4095.0f) * (vol / 4095.0f);

  if (which >= 0 && sdOk) readStation(which, mono, FRAMES);
  else for (int j = 0; j < FRAMES; j++) mono[j] = random(-2500, 2500);

  for (int j = 0; j < FRAMES; j++) out[2 * j] = out[2 * j + 1] = mono[j] * gain;
  i2s.write((uint8_t *)out, sizeof(out));

  if (millis() - lastLog > 500) {
    lastLog = millis();
    logln(String("tune=") + tune + "  vol=" + vol + "  playing=" + (which == 0 ? "station 1" : which == 1 ? "station 2" : "static") + (sdOk ? "" : "  (SD not ready)"));
  }
}
