// mp3 player for the cat board
// USB Mode: USB-OTG, USB CDC On Boot: Disabled, PSRAM: QSPI
// needs ESP32-audioI2S 3.4.2, usb-c headphones are silent on newer ones

#include <SD_MMC.h>
#include <SPI.h>
#include <USB.h>
#include <USBMSC.h>
#include <Adafruit_ST7789.h>
#include <Audio.h>
#include "matrix.h"
#include "headphones.h"

#define LCD_SCK 12
#define LCD_MOSI 13
#define LCD_CS 14
#define LCD_DC 21
#define LCD_BL 47

#define PREV 48
#define PLAY 42
#define NEXT 41
#define KNOB_A 46
#define KNOB_B 9

#define I2S_BCLK 44
#define I2S_LRC 43
#define I2S_DOUT 2
#define AMP_ON 1
#define HEADPHONES 40

Adafruit_ST7789 screen(&SPI, LCD_CS, LCD_DC, -1);
Audio audio;
USBMSC usbDrive;

String songs[500];
int songCount = 0;
int current = 0;
int volume = 8;
int lastKnob = HIGH;
bool paused = false;
bool uploading = false;
bool usbAudio = false;
unsigned long lastCheck = 0;
unsigned long lastDraw = 0;

volatile bool songEnded = false;
volatile bool pluggedIn = false;

void showText(String big, String small) {
  screen.fillScreen(ST77XX_BLACK);
  screen.setTextSize(3);
  screen.setCursor(0, 40);
  screen.print(big);
  screen.setTextSize(2);
  screen.setCursor(0, 200);
  screen.print(small);
}

void showTime() {
  int now = audio.getAudioCurrentTime();
  int total = audio.getAudioFileDuration();
  screen.setTextSize(2);
  screen.setCursor(0, 200);
  screen.printf("%d:%02d / %d:%02d  vol %d %s ", now / 60, now % 60, total / 60, total % 60, volume, paused ? "||" : "  ");
}

void findSongs() {
  songCount = 0;
  File root = SD_MMC.open("/");
  File file = root.openNextFile();
  while (file && songCount < 500) {
    String name = file.name();
    if (name.endsWith(".mp3") && !name.startsWith(".")) {
      songs[songCount] = name;
      songCount++;
    }
    file = root.openNextFile();
  }
}

void playSong(int i) {
  if (songCount == 0) {
    showText("No songs", "Plug into a laptop");
    return;
  }
  current = (i + songCount) % songCount;
  paused = false;
  audio.connecttoFS(SD_MMC, ("/" + songs[current]).c_str());
  songEnded = false;
  String title = songs[current];
  title.replace(".mp3", "");
  showText(title.substring(0, 80), "");
}

void audioInfo(Audio::msg_t m) {
  if (m.e == Audio::evt_eof) songEnded = true;
}

bool pressed(int pin) {
  if (digitalRead(pin) == HIGH) return false;
  delay(20);
  while (digitalRead(pin) == LOW) audio.loop();
  delay(20);
  return true;
}

// usb upload

int32_t usbRead(uint32_t block, uint32_t offset, void *data, uint32_t size) {
  if (!uploading) return -1;
  for (uint32_t i = 0; i < size / 512; i++) {
    if (!SD_MMC.readRAW((uint8_t *)data + i * 512, block + i)) return -1;
  }
  return size;
}

int32_t usbWrite(uint32_t block, uint32_t offset, uint8_t *data, uint32_t size) {
  if (!uploading) return -1;
  for (uint32_t i = 0; i < size / 512; i++) {
    if (!SD_MMC.writeRAW(data + i * 512, block + i)) return -1;
  }
  return size;
}

bool usbEject(uint8_t power, bool start, bool eject) {
  if (eject && !start) pluggedIn = false;
  return true;
}

void usbEvent(void *arg, esp_event_base_t base, int32_t id, void *data) {
  if (id == ARDUINO_USB_STARTED_EVENT) pluggedIn = true;
  if (id == ARDUINO_USB_STOPPED_EVENT || id == ARDUINO_USB_SUSPEND_EVENT) pluggedIn = false;
}

void startUpload() {
  audio.stopSong();
  uploading = true;
  usbDrive.mediaPresent(true);
  showText("Copy songs to the drive", "Eject when done");
}

void stopUpload() {
  usbDrive.mediaPresent(false);
  uploading = false;
  delay(200);
  SD_MMC.end();
  SD_MMC.begin();
  findSongs();
  playSong(0);
}

void setup() {
  pinMode(PREV, INPUT_PULLUP);
  pinMode(PLAY, INPUT_PULLUP);
  pinMode(NEXT, INPUT_PULLUP);
  pinMode(KNOB_A, INPUT_PULLUP);
  pinMode(KNOB_B, INPUT_PULLUP);
  pinMode(HEADPHONES, INPUT);
  pinMode(USB_POWER, OUTPUT);
  digitalWrite(USB_POWER, LOW);
  pinMode(AMP_ON, OUTPUT);
  pinMode(LCD_BL, OUTPUT);
  digitalWrite(LCD_BL, HIGH);

  startMatrix();
  updateMatrix();

  SPI.begin(LCD_SCK, -1, LCD_MOSI, LCD_CS);
  screen.init(240, 320);
  screen.setRotation(1);
  screen.setTextColor(ST77XX_WHITE, ST77XX_BLACK);

  SD_MMC.setPins(18, 17, 8, 3, 15, 16);
  if (!SD_MMC.begin()) {
    showText("No SD card", "");
    while (true) delay(1000);
  }

  Audio::audio_info_callback = audioInfo;
  audio.setPinout(I2S_BCLK, I2S_LRC, I2S_DOUT);
  audio.setVolume(volume);

  int song = 0;
  if (esp_reset_reason() == ESP_RST_SW) {
    usbAudio = bootMode == HEADPHONE_MODE;
    song = savedSong;
  }
  bootMode = 0;

  if (usbAudio) {
    findSongs();
    startHeadphones();
    playSong(song);
    return;
  }

  usbDrive.vendorID("catloaf");
  usbDrive.productID("songs");
  usbDrive.onRead(usbRead);
  usbDrive.onWrite(usbWrite);
  usbDrive.onStartStop(usbEject);
  usbDrive.begin(SD_MMC.numSectors(), 512);
  USB.onEvent(usbEvent);
  USB.begin();

  findSongs();
  playSong(song);
}

void loop() {
  audio.loop();
  updateMatrix();

  if (pluggedIn && !uploading) startUpload();
  if (!pluggedIn && uploading) stopUpload();
  if (uploading) return;

  if (usbAudio && earbudsGone) restartAs(0, current);
  if (!usbAudio && millis() - lastCheck > 1000) {
    lastCheck = millis();
    if (usbHeadphones()) restartAs(HEADPHONE_MODE, current);
  }
  if (songCount == 0) return;

  if (pressed(PREV)) playSong(current - 1);
  if (pressed(NEXT) || songEnded) playSong(current + 1);
  if (pressed(PLAY)) {
    audio.pauseResume();
    paused = !paused;
  }

  int knob = digitalRead(KNOB_A);
  if (knob == LOW && lastKnob == HIGH) {
    volume += digitalRead(KNOB_B) ? 1 : -1;
    volume = constrain(volume, 0, 21);
    audio.setVolume(volume);
  }
  lastKnob = knob;

  // mute the speaker when headphones are in
  digitalWrite(AMP_ON, !digitalRead(HEADPHONES) && !earbudsReady);

  if (millis() - lastDraw > 500) {
    lastDraw = millis();
    showTime();
  }
}
