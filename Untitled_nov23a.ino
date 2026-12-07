#include "thingProperties.h"

unsigned long ultimaLectura = 0;

void setup() {
  Serial.begin(115200);
  delay(1500);

  initProperties();
  ArduinoCloud.begin(ArduinoIoTPreferredConnection);
  setDebugMessageLevel(2);
  ArduinoCloud.printDebugInfo();
}

void loop() {
  ArduinoCloud.update();

  if (millis() - ultimaLectura >= 5000) {
    ultimaLectura = millis();

    // Valores simulados realistas (entre 21.0°C y 24.0°C, y 45% a 55% humedad)
    temperatura = random(210, 240) / 10.0;
    Humidity = random(450, 550) / 10.0;

    Serial.print("Temperatura (simulada): ");
    Serial.print(temperatura);
    Serial.print(" °C | Humedad (simulada): ");
    Serial.print(Humidity);
    Serial.println(" %");
  }
}

void onTemperaturaChange() {
}
