#include <Wire.h>

#define I2C_DEV_ADDR 0x55

volatile uint32_t rx_count = 0;
volatile uint8_t last_checksum = 0;

void onReceive(int len) {
  uint8_t sum = 0;
  while (Wire.available()) {
    uint8_t b = Wire.read();
    sum ^= b;
  }
  last_checksum = sum;
  rx_count++;
}

void onRequest() {
  Wire.write(last_checksum); // send checksum as ACK
}

void setup() {
  Serial.begin(115200);
  Wire.onReceive(onReceive);
  Wire.onRequest(onRequest);
  Wire.begin((uint8_t)I2C_DEV_ADDR);  // SDA=21, SCL=22 default
  Serial.println("I2C Slave ready");
}

void loop() {
  // Optional debug info every 2 seconds
  static uint32_t t0 = 0;
  if (millis() - t0 > 2000) {
    t0 = millis();
    Serial.printf("Received: %lu packets\n", rx_count);
  }
}
