#include <Wire.h>

static const uint8_t MPU_ADDR = 0x68;   
static const int SDA_PIN = 21;
static const int SCL_PIN = 22;

static const uint32_t PERIOD_MS = 10;   // 100 Hz
uint32_t last_ms = 0;
bool streaming = false;

void mpuWrite(uint8_t reg, uint8_t val) {
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(reg);  
  Wire.write(val);
  Wire.endTransmission(true);
}

bool mpuRead14(int16_t &ax, int16_t &ay, int16_t &az, int16_t &gx, int16_t &gy, int16_t &gz) {
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x3B); // ACCEL_XOUT_H
  if (Wire.endTransmission(false) != 0) return false;

  if (Wire.requestFrom((int)MPU_ADDR, 14, true) != 14) return false;

  ax = (Wire.read() << 8) | Wire.read();
  ay = (Wire.read() << 8) | Wire.read();
  az = (Wire.read() << 8) | Wire.read();
  Wire.read(); Wire.read(); // temp ignore
  gx = (Wire.read() << 8) | Wire.read();
  gy = (Wire.read() << 8) | Wire.read();
  gz = (Wire.read() << 8) | Wire.read();
  return true;
}

void setup() {
  Serial.begin(115200);
  delay(300);

  Wire.begin(SDA_PIN, SCL_PIN);
  Wire.setClock(400000);

  // Wake up MPU6050
  mpuWrite(0x6B, 0x00);
  // Optional DLPF reduce noise
  mpuWrite(0x1A, 0x03);

  Serial.println("t_ms,ax,ay,az,gx,gy,gz");
  Serial.println("# send 's' to start, 'p' to pause");
}

void loop() {
  while (Serial.available()) {
    char c = (char)Serial.read();
    if (c == 's' || c == 'S') streaming = true;
    if (c == 'p' || c == 'P') streaming = false;
  }

  uint32_t now = millis();
  if (now - last_ms < PERIOD_MS) return;
  last_ms = now;

  if (!streaming) return;

  int16_t ax, ay, az, gx, gy, gz;
  if (!mpuRead14(ax, ay, az, gx, gy, gz)) return;

  Serial.print(now); Serial.print(",");
  Serial.print(ax);  Serial.print(",");
  Serial.print(ay);  Serial.print(",");
  Serial.print(az);  Serial.print(",");
  Serial.print(gx);  Serial.print(",");
  Serial.print(gy);  Serial.print(",");
  Serial.println(gz);
}
