
#include <Wire.h>

const byte SENSOR = 0x68;
const int THRESHOLD = 6000;

bool readAcceleration(int16_t &ax, int16_t &ay, int16_t &az) {
  Wire.beginTransmission(SENSOR);
  Wire.write(0x3B);

  if (Wire.endTransmission(false) != 0) return false;
  if (Wire.requestFrom(SENSOR, (byte)6) != 6) return false;

  ax = (int16_t)((Wire.read() << 8) | Wire.read());
  ay = (int16_t)((Wire.read() << 8) | Wire.read());
  az = (int16_t)((Wire.read() << 8) | Wire.read());

  return true;
}

void setup() {
  Serial.begin(9600);
  Wire.begin();

  Wire.beginTransmission(SENSOR);
  Wire.write(0x6B);
  Wire.write(0x00);
  Wire.endTransmission();

  delay(200);
}

void loop() {
  int16_t ax, ay, az;

  if (!readAcceleration(ax, ay, az)) {
    Serial.println("CENTER");
    delay(100);
    return;
  }

  if (ax > THRESHOLD) {
    Serial.println("RIGHT");
  } else if (ax < -THRESHOLD) {
    Serial.println("LEFT");
  } else if (ay > THRESHOLD) {
    Serial.println("FORWARD");
  } else if (ay < -THRESHOLD) {
    Serial.println("BACKWARD");
  } else {
    Serial.println("CENTER");
  }

  delay(100);
}
