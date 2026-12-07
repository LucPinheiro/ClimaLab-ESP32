// Plantilla equivalente al archivo que genera Arduino IoT Cloud para ClimaLab_Thing.
// Si trabajas desde el editor web de Arduino Cloud, este archivo se regenera solo.
// Las credenciales NO van aquí: van en arduino_secrets.h (ver arduino_secrets.example.h).

#include <ArduinoIoTCloud.h>
#include <Arduino_ConnectionHandler.h>
#include "arduino_secrets.h"

const char DEVICE_LOGIN_NAME[] = SECRET_DEVICE_ID;

const char SSID[]       = SECRET_SSID;          // Nombre de la red WiFi (2.4 GHz)
const char PASS[]       = SECRET_OPTIONAL_PASS; // Contraseña de la red
const char DEVICE_KEY[] = SECRET_DEVICE_KEY;    // Secret Key del dispositivo

void onTemperaturaChange();

float temperatura;                // °C — lectura/escritura, publicación cada 5 s
CloudRelativeHumidity Humidity;   // %  — solo lectura, publicación cada 5 s

void initProperties() {
  ArduinoCloud.setBoardId(DEVICE_LOGIN_NAME);
  ArduinoCloud.setSecretDeviceKey(DEVICE_KEY);
  ArduinoCloud.addProperty(temperatura, READWRITE, 5 * SECONDS, onTemperaturaChange);
  ArduinoCloud.addProperty(Humidity, READ, 5 * SECONDS, NULL);
}

WiFiConnectionHandler ArduinoIoTPreferredConnection(SSID, PASS);
