#define WFULL_PIN 4

uint8_t counter = 1;

void setup() {
    Serial.begin(115200);
    Serial2.begin(115200, SERIAL_8N1, 16, 17); // TX=17 to FIFO RX=16
    pinMode(WFULL_PIN, INPUT);
    Serial.println("ESP1: Fast TX started.");
}

void loop() {
    if (digitalRead(WFULL_PIN) == LOW) {
        Serial2.write(counter);
        Serial.printf("[TX] Sent: 0x%02X\n", counter);
        counter++;
    } else {
        Serial.println("[TX] FIFO FULL - waiting...");
    }
    delay(150); // Fast write rate
}