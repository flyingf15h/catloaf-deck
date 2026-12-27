// usb-c headphones
// the usb port can only be one thing at a time, so when headphones show up the
// board restarts with the port as a host that sends 5V out and streams audio

#include <usb/usb_host.h>
#include "src/usb_host_uac/uac_host.h"

#define USB_POWER 37   // 5V out of the usb-c port
#define CC_DRIVE 35    // 10k to both CC pins
#define CC_SENSE 5     // average of both CC pins

#define HEADPHONE_MODE 0xCA7
RTC_NOINIT_ATTR uint32_t bootMode;
RTC_NOINIT_ATTR int savedSong;

uac_host_device_handle_t earbuds = NULL;
volatile bool earbudsReady = false;
volatile bool earbudsGone = false;
QueueHandle_t newDevice;

// a charger or laptop puts a voltage on CC, headphones only pull it down
bool usbHeadphones() {
  pinMode(CC_DRIVE, INPUT);
  delay(2);
  if (analogReadMilliVolts(CC_SENSE) > 100) return false;
  pinMode(CC_DRIVE, OUTPUT);
  digitalWrite(CC_DRIVE, HIGH);
  delay(2);
  int mv = analogReadMilliVolts(CC_SENSE);
  pinMode(CC_DRIVE, INPUT);
  // about 1110 with nothing plugged in, 890 with headphones
  return mv > 750 && mv < 1000;
}

void restartAs(uint32_t mode, int song) {
  digitalWrite(USB_POWER, LOW);
  bootMode = mode;
  savedSong = song;
  delay(100);
  ESP.restart();
}

void earbudsEvent(uac_host_device_handle_t dev, const uac_host_device_event_t event, void *arg) {
  if (event == UAC_HOST_DRIVER_EVENT_DISCONNECTED) {
    earbudsReady = false;
    earbudsGone = true;
  }
}

void uacEvent(uint8_t addr, uint8_t iface, const uac_host_driver_event_t event, void *arg) {
  if (event != UAC_HOST_DRIVER_EVENT_TX_CONNECTED) return;
  uint16_t dev = addr << 8 | iface;
  xQueueSend(newDevice, &dev, 0);
}

void usbTask(void *arg) {
  while (true) {
    uint32_t flags;
    usb_host_lib_handle_events(portMAX_DELAY, &flags);
  }
}

void openTask(void *arg) {
  uint16_t dev;
  while (true) {
    xQueueReceive(newDevice, &dev, portMAX_DELAY);
    if (earbudsReady) continue;
    uac_host_device_config_t config = {};
    config.addr = dev >> 8;
    config.iface_num = dev & 0xFF;
    config.buffer_size = 19200;
    config.buffer_threshold = 4800;
    config.callback = earbudsEvent;
    if (uac_host_device_open(&config, &earbuds) != ESP_OK) continue;

    uac_host_stream_config_t stream = {};
    stream.channels = 2;
    stream.bit_resolution = 16;
    stream.sample_freq = 48000;
    if (uac_host_device_start(earbuds, &stream) != ESP_OK) {
      uac_host_device_close(earbuds);
      continue;
    }
    uac_host_device_set_mute(earbuds, false);
    uac_host_device_set_volume(earbuds, 60);
    earbudsReady = true;
  }
}

bool startHeadphones() {
  newDevice = xQueueCreate(4, sizeof(uint16_t));
  digitalWrite(USB_POWER, HIGH);
  delay(200);

  usb_host_config_t host = {};
  host.intr_flags = ESP_INTR_FLAG_LOWMED;
  if (usb_host_install(&host) != ESP_OK) return false;
  xTaskCreatePinnedToCore(usbTask, "usb", 4096, NULL, 5, NULL, 0);

  uac_host_driver_config_t driver = {};
  driver.create_background_task = true;
  driver.task_priority = 5;
  driver.stack_size = 4096;
  driver.core_id = 0;
  driver.callback = uacEvent;
  if (uac_host_install(&driver) != ESP_OK) return false;
  xTaskCreatePinnedToCore(openTask, "earbuds", 4096, NULL, 4, NULL, 0);
  return true;
}

// the audio library hands over every block of stereo samples here
// headphones run at 48kHz and most songs are 44.1kHz, so stretch them to fit
extern Audio audio;
void audio_process_i2s(int16_t *samples, int32_t count, bool *continueI2S) {
  *continueI2S = !earbudsReady;
  if (!earbudsReady || count == 0) return;

  static int16_t out[256 * 2];
  static float pos = 0;
  static int16_t last[2] = {0, 0};
  float step = audio.getSampleRate() / 48000.0;
  int n = 0;

  // pos 0 is the last sample of the previous block
  while (pos < count) {
    int i = pos;
    float mix = pos - i;
    for (int ch = 0; ch < 2; ch++) {
      int16_t a = i == 0 ? last[ch] : samples[(i - 1) * 2 + ch];
      int16_t b = samples[i * 2 + ch];
      out[n * 2 + ch] = a + (b - a) * mix;
    }
    pos += step;
    if (++n == 256) {
      uac_host_device_write(earbuds, (uint8_t *)out, n * 4, pdMS_TO_TICKS(100));
      n = 0;
    }
  }
  if (n) uac_host_device_write(earbuds, (uint8_t *)out, n * 4, pdMS_TO_TICKS(100));
  pos -= count;
  last[0] = samples[(count - 1) * 2];
  last[1] = samples[(count - 1) * 2 + 1];
}
