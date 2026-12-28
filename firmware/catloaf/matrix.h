// 12x7 led matrix on the IS31FL3731

#include <Wire.h>

#define MATRIX 0x74
#define COLS 12
#define ROWS 7
#define BRIGHTNESS 40  // 0 to 255

// # is bright, + is dim
const char eyes[ROWS][COLS + 1] = {
  "............",
  "..+#+..+#+..",
  "..###..###..",
  "..###..###..",
  "..###..###..",
  "..+#+..+#+..",
  "............",
};

uint8_t leds[ROWS][COLS];
unsigned long lastFrame = 0;

void matrixWrite(uint8_t reg, uint8_t value) {
  Wire.beginTransmission(MATRIX);
  Wire.write(reg);
  Wire.write(value);
  Wire.endTransmission();
}

// each half of the matrix is 6 columns with each led between 2 pins
// the row pin is the + side, the chip counts by the - side
int ledRegister(int row, int col) {
  int half = col / 6;
  int minus = col % 6;
  if (minus >= row) minus++;
  int plus = row < minus ? row : row - 1;
  return minus * 16 + half * 8 + plus;
}

void showLeds() {
  uint8_t out[ROWS * 16] = {0};
  for (int r = 0; r < ROWS; r++) {
    for (int c = 0; c < COLS; c++) {
      out[ledRegister(r, c)] = leds[r][c];
    }
  }
  for (int i = 0; i < ROWS * 16; i += 16) {
    Wire.beginTransmission(MATRIX);
    Wire.write(0x24 + i);
    Wire.write(out + i, 16);
    Wire.endTransmission();
  }
}

void startMatrix() {
  Wire.begin(6, 7, 400000);
  matrixWrite(0xFD, 0x0B); // settings page
  matrixWrite(0x0A, 0); // off while setting up
  matrixWrite(0x00, 0); // show one picture
  matrixWrite(0x01, 0);
  matrixWrite(0xFD, 0); // picture 0 page
  for (int i = 0; i < 0x12; i++) matrixWrite(i, 0xFF); // turn every led on
  for (int i = 0x12; i < 0x24; i++) matrixWrite(i, 0); // no blinking
  for (int i = 0x24; i < 0xB4; i++) matrixWrite(i, 0); // brightness 0
  matrixWrite(0xFD, 0x0B);
  matrixWrite(0x0A, 1);
  matrixWrite(0xFD, 0);
}

void drawEyes() {
  bool blink = millis() % 4000 < 150;
  for (int r = 0; r < ROWS; r++) {
    for (int c = 0; c < COLS; c++) {
      leds[r][c] = 0;
      if (blink && r != 3) continue; // blinking state
      if (eyes[r][c] == '#') leds[r][c] = BRIGHTNESS;
      if (eyes[r][c] == '+') leds[r][c] = BRIGHTNESS / 6;
    }
  }
}

void updateMatrix() {
  if (millis() - lastFrame < 40) return;
  lastFrame = millis();
  drawEyes();
  showLeds();
}
