#include <Wire.h>

// ================== CONFIG ==================
static const uint8_t MPU_ADDR = 0x68;   // بدّلها 0x69 إذا I2C scanner عطاك 0x69
static const int SDA_PIN = 21;
static const int SCL_PIN = 22;

static const uint32_t PERIOD_MS = 10;   // 100 Hz
uint32_t last_ms = 0;
bool streaming = false;

// ================== MPU LOW LEVEL ==================
void mpuWrite(uint8_t reg, uint8_t val) {
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(reg);
  Wire.write(val);
  Wire.endTransmission(true);
}

bool mpuRead14(int16_t &ax, int16_t &ay, int16_t &az,
               int16_t &gx, int16_t &gy, int16_t &gz) {

  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x3B); // ACCEL_XOUT_H
  if (Wire.endTransmission(false) != 0) return false;

  if (Wire.requestFrom((int)MPU_ADDR, 14, true) != 14) return false;

  ax = (Wire.read() << 8) | Wire.read();
  ay = (Wire.read() << 8) | Wire.read();
  az = (Wire.read() << 8) | Wire.read();
  Wire.read(); Wire.read(); // ignore temp
  gx = (Wire.read() << 8) | Wire.read();
  gy = (Wire.read() << 8) | Wire.read();
  gz = (Wire.read() << 8) | Wire.read();
  return true;
}

// ================== SETUP ==================
void setup() {
  Serial.begin(115200);
  delay(1000);

  Serial.println();
  Serial.println("ESP32 + MPU6050 starting...");

  Wire.begin(SDA_PIN, SCL_PIN);
  Wire.setClock(100000);   // 🔴 مهم: 100kHz آمن

  // test I2C presence
  Wire.beginTransmission(MPU_ADDR);
  if (Wire.endTransmission() != 0) {
    Serial.println("❌ MPU6050 NOT FOUND on I2C");
  } else {
    Serial.println("✅ MPU6050 detected");
  }

  // Wake up MPU6050
  mpuWrite(0x6B, 0x00);
  delay(100);

  // Digital Low Pass Filter (reduce noise)
  mpuWrite(0x1A, 0x03);

  Serial.println("t_ms,ax,ay,az,gx,gy,gz");
  Serial.println("# send 's' to start, 'p' to pause");
}

// ================== LOOP ==================
void loop() {

  // ---- serial commands ----
  while (Serial.available()) {
    char c = (char)Serial.read();
    if (c == 's' || c == 'S') {
      streaming = true;
      Serial.println("# STREAM ON");
    }
    if (c == 'p' || c == 'P') {
      streaming = false;
      Serial.println("# STREAM OFF");
    }
  }

  uint32_t now = millis();
  if (now - last_ms < PERIOD_MS) return;
  last_ms = now;

  if (!streaming) return;

  int16_t ax, ay, az, gx, gy, gz;
  if (!mpuRead14(ax, ay, az, gx, gy, gz)) {
    Serial.println("# MPU READ FAIL");
    delay(50);
    return;
  }

  // ---- output CSV ----
  Serial.print(now); Serial.print(",");
  Serial.print(ax);  Serial.print(",");
  Serial.print(ay);  Serial.print(",");
  Serial.print(az);  Serial.print(",");
  Serial.print(gx);  Serial.print(",");
  Serial.print(gy);  Serial.print(",");
  Serial.println(gz);
}
