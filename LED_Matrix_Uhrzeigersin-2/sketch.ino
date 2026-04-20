#include <MD_MAX72xx.h>
#include <SPI.h>

// MAX7219 SPI Pins (laut JSON)
#define DATA_PIN 23   // DIN
#define CS_PIN   5    // CS
#define CLK_PIN  18   // CLK

// Anzahl der Matrix-Module
#define MAX_DEVICES 1

// Hardware-Typ für Wokwi MAX7219 Matrix
#define HARDWARE_TYPE MD_MAX72XX::FC16_HW

MD_MAX72XX mx = MD_MAX72XX(HARDWARE_TYPE, DATA_PIN, CLK_PIN, CS_PIN, MAX_DEVICES);

const int mybutton = 34;

void setup() {
  Serial.begin(115200);

  pinMode(mybutton, INPUT);

  mx.begin();
  mx.control(MD_MAX72XX::INTENSITY, 8); // Helligkeit 0–15
  mx.clear();

  // Beim Start alle LEDs einschalten
  for (uint8_t col = 0; col < 8 * MAX_DEVICES; col++) {
    mx.setColumn(col, 0xFF);
  }
}

void loop() {
  // Button gedrückt → LEDs an
  if (digitalRead(mybutton)) {
    for (uint8_t col = 0; col < 8 * MAX_DEVICES; col++) {
      mx.setColumn(col, 0xFF);
    }
  }
  // Button nicht gedrückt → LEDs aus
  else {
    mx.clear();
  }

  delay(50);
}
