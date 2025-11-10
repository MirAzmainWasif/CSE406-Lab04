#include <Wire.h>

#define I2C_DEV_ADDR 0x55

struct TestCase {
  uint32_t freq;
  uint16_t size;
  uint16_t gap;
};

TestCase tests[] = {
  {100000, 10, 0},
  {100000, 10, 10},
  {100000, 50, 0},
  {100000, 50, 10},
  {400000, 10, 0},
  {400000, 10, 10},
  {400000, 50, 0},
  {400000, 50, 10}
};

uint8_t tx_buf[100];
uint8_t rx_buf[32];

void setup() {
  Serial.begin(115200);
  Wire.begin();
  Serial.println("\nESP32 I2C Master ready");
  Serial.println("Freq(Hz)\tSize(B)\tGap(ms)\tThroughput(B/s)\tMsg/s\tError(%)");
}

void loop() {
  static bool done = false;
  if (done) return;
  done = true;

  for (int t = 0; t < 8; t++) {
    uint32_t freq = tests[t].freq;
    uint16_t size = tests[t].size;
    uint16_t gap  = tests[t].gap;

    Wire.setClock(freq);
    delay(200);

    uint32_t start = millis();
    uint32_t sent = 0, acked = 0;

    while (millis() - start < 2000) {  // 2 seconds test
      // Fill buffer with pattern
      for (int i = 0; i < size; i++) tx_buf[i] = i + sent;

      Wire.beginTransmission(I2C_DEV_ADDR);
      Wire.write(tx_buf, size);
      uint8_t err = Wire.endTransmission(true);

      if (err == 0) {
        // request 1 byte ACK
        uint8_t n = Wire.requestFrom(I2C_DEV_ADDR, (uint8_t)1);
        if (n == 1) {
          Wire.readBytes(rx_buf, 1);
          acked++;
        }
      }

      sent++;
      if (gap > 0) delay(gap);
    }

    float duration = (millis() - start) / 1000.0;
    float throughput = (acked * size) / duration;
    float msg_s = acked / duration;
    float error = sent ? (100.0 * (sent - acked) / sent) : 0;

    Serial.printf("%lu\t%d\t%d\t%.2f\t%.2f\t%.2f\n", freq, size, gap, throughput, msg_s, error);
    delay(500);
  }
}
