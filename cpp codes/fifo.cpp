

#include "AsyncFIFO.h"

#define WFULL_PIN   4
#define REMPTY_PIN  5

AsyncFIFO fifo;

unsigned long lastWclk = 0;
unsigned long lastRclk = 0;

void setup() {
    Serial.begin(115200);
    // UART1 from ESP1 (TX): RX=16, TX=17 at 115200 baud
    Serial1.begin(115200, SERIAL_8N1, 16, 17);
    // UART2 to ESP3 (RX):   RX=26, TX=27 at 9600 baud
    Serial2.begin(9600, SERIAL_8N1, 26, 27);

    pinMode(WFULL_PIN, OUTPUT);
    pinMode(REMPTY_PIN, OUTPUT);

    fifo.reset();
    digitalWrite(WFULL_PIN, fifo.wfull);
    digitalWrite(REMPTY_PIN, fifo.rempty);
    Serial.println("ESP2: Async FIFO ready.");
}

void loop() {
    unsigned long now = millis();

    // Fast write clock domain (wclk every 10 ms)
    if (now - lastWclk >= 10) {
        lastWclk = now;
        if (Serial1.available() && !fifo.wfull) {
            uint8_t b = Serial1.read();
            fifo.tickWrite(true, b);
            Serial.printf("[FIFO] Wrote: 0x%02X | wfull=%d\n", b, fifo.wfull);
        } else {
            // Free-running clock so d1/d2 synchronizer clears wfull
            fifo.tickWrite(false, 0);
        }
        digitalWrite(WFULL_PIN, fifo.wfull);
    }

    // Slow read clock domain (rclk every 40 ms)
    if (now - lastRclk >= 40) {
        lastRclk = now;
        if (Serial2.available() && !fifo.rempty) {
            char req = Serial2.read();
            if (req == 'R') {
                uint8_t outByte = fifo.rdata();
                Serial2.write(outByte);
                fifo.tickRead(true);
                Serial.printf("[FIFO] Read:  0x%02X | rempty=%d\n", outByte, fifo.rempty);
            } else {
                fifo.tickRead(false);
            }
        } else {
            // Free-running clock so d1/d2 synchronizer clears rempty
            fifo.tickRead(false);
        }
        digitalWrite(REMPTY_PIN, fifo.rempty);
    }
}

