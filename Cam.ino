#include <Arduino.h>
#include "esp_camera.h"

// AI-Thinker ESP32-CAM Pin Definitions
#define PWDN_GPIO_NUM     32
#define RESET_GPIO_NUM    -1
#define XCLK_GPIO_NUM      0
#define SIOD_GPIO_NUM     26
#define SIOC_GPIO_NUM     27
#define Y9_GPIO_NUM       35
#define Y8_GPIO_NUM       34
#define Y7_GPIO_NUM       39
#define Y6_GPIO_NUM       36
#define Y5_GPIO_NUM       21
#define Y4_GPIO_NUM       19
#define Y3_GPIO_NUM       18
#define Y2_GPIO_NUM        5
#define VSYNC_GPIO_NUM    25
#define HREF_GPIO_NUM     23
#define PCLK_GPIO_NUM     22
//uart
#define RXD2 14
#define TXD2 15

void setup() {
  Serial.begin(115200);

  //uart communication
  Serial2.begin(115200, SERIAL_8N1, RXD2, TXD2);

  camera_config_t config = {};
  config.ledc_channel = LEDC_CHANNEL_0;
  config.ledc_timer = LEDC_TIMER_0;
  config.pin_d0 = Y2_GPIO_NUM;
  config.pin_d1 = Y3_GPIO_NUM;
  config.pin_d2 = Y4_GPIO_NUM;
  config.pin_d3 = Y5_GPIO_NUM;
  config.pin_d4 = Y6_GPIO_NUM;
  config.pin_d5 = Y7_GPIO_NUM;
  config.pin_d6 = Y8_GPIO_NUM;
  config.pin_d7 = Y9_GPIO_NUM;
  config.pin_xclk = XCLK_GPIO_NUM;
  config.pin_pclk = PCLK_GPIO_NUM;
  config.pin_vsync = VSYNC_GPIO_NUM;
  config.pin_href = HREF_GPIO_NUM;
  config.pin_sccb_sda = SIOD_GPIO_NUM;
  config.pin_sccb_scl = SIOC_GPIO_NUM;
  config.pin_pwdn = PWDN_GPIO_NUM;
  config.pin_reset = RESET_GPIO_NUM;
  config.xclk_freq_hz = 20000000;

  config.pixel_format = PIXFORMAT_RGB565;
  config.frame_size = FRAMESIZE_QVGA; 
  config.fb_count = 1;

  if (esp_camera_init(&config) != ESP_OK) {
    Serial.println("Camera init failed");
    Serial2.println("Camera init failed");
    return;
  }

  // turn off flash
  pinMode(4, OUTPUT);
  digitalWrite(4, LOW);

  // use manual values, not auto
  sensor_t* s = esp_camera_sensor_get();
  s->set_whitebal(s, 0);       // Auto white balance OFF
  s->set_awb_gain(s, 0);       // Auto WB gain OFF
  s->set_exposure_ctrl(s, 0);  // Auto exposure OFF
  s->set_aec2(s, 0);           // Auto exposure DSP OFF
  s->set_gain_ctrl(s, 0);      // Auto gain OFF
  s->set_aec_value(s, 521);    // Manual exposure = 521
  s->set_agc_gain(s, 0);       // Manual gain = 0

}

void loop() {
  //wait for command from arduino
  if (Serial2.available() > 0) {
    String cmd = Serial2.readStringUntil('\n');
    cmd.trim();

    if (cmd == "SNAP") {
      // Flush the stale frame
      camera_fb_t *fb = esp_camera_fb_get();
      if (fb) {
        esp_camera_fb_return(fb);
      }

      // grab a fresh frame
      fb = esp_camera_fb_get();
      if (!fb) {
        Serial.println("Camera capture failed");
        Serial2.println("Camera capture failed");
        return;
      }

  uint32_t rTotal = 0, gTotal = 0, bTotal = 0;
  uint32_t rPeak = 0, gPeak = 0, bPeak = 0;
  int sampleCount = 0;

  //taking avg of upper right corner
  for (int y = 95; y < 133; y++) {
    for (int x = 50; x < 161; x++) {
      int index = (y * fb->width + x) * 2;
      // Combine two bytes into 16-bit RGB565 value (big-endian)
      uint16_t pixel = (fb->buf[index] << 8) | fb->buf[index + 1];

      // Extract 5-bit R, 6-bit G, 5-bit B and scale to 0-255
      uint8_t r = ((pixel >> 11) & 0x1F) * 255 / 31;
      uint8_t g = ((pixel >> 5) & 0x3F) * 255 / 63;
      uint8_t b = (pixel & 0x1F) * 255 / 31;

      rTotal += r;
      gTotal += g;
      bTotal += b;

      if(r > rPeak){
        rPeak = r;
      }
      if(b > bPeak){
        bPeak = b;
      }
      if(g > gPeak){
        gPeak = g;
      }
      sampleCount++;
    }
  }

  uint8_t avgR = rTotal / sampleCount;
  uint8_t avgG = gTotal / sampleCount;
  uint8_t avgB = bTotal / sampleCount;


  esp_camera_fb_return(fb);
  
  Serial.printf("%u,%u,%u,%u,%u,%u\n", avgR, avgG, avgB, rPeak, gPeak, bPeak);
  Serial2.printf("%u,%u,%u,%u,%u,%u\n", avgR, avgG, avgB, rPeak, gPeak, bPeak);
  delay(100);
    }
  }
}
