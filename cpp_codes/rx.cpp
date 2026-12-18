#define REMPTY_PIN 5

uint8_t expected = 1;

void setup() {
    Serial.begin(115200);
    Serial2.begin(9600, SERIAL_8N1, 16, 17); // RX=16 from FIFO TX=27, TX=17 to FIFO RX=26
    pinMode(REMPTY_PIN, INPUT);
    Serial.println("ESP3: Slow RX started.");
}

void loop() {
    if (digitalRead(REMPTY_PIN) == LOW) {
        Serial2.write('R'); // Request 1 byte from FIFO

        unsigned long start = millis();
        while (!Serial2.available() && (millis() - start < 200)) {
            // Wait for FIFO response
        }

        if (Serial2.available()) {
            uint8_t data = Serial2.read();
            if (data == expected) {
                Serial.printf("[RX] Got: 0x%02X (OK)\n", data);
            } else {
                Serial.printf("[RX] ERROR! Expected 0x%02X, Got 0x%02X\n", expected, data);
            }
            expected++;
        }
    } else {
        Serial.println("[RX] FIFO EMPTY - waiting...");
    }
    delay(600); // Slow read rate
}