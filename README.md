<div align="center">

# 🌡️ ClimaLab-ESP32

### Telemetría ambiental en tiempo real con ESP32 + Arduino IoT Cloud

**Proyecto 01** del portafolio [`esp32-cloud-sensors-portfolio`](https://github.com/LucPinheiro/esp32-cloud-sensors-portfolio)

![ESP32](https://img.shields.io/badge/ESP32-WROVER-E7352C?style=for-the-badge&logo=espressif&logoColor=white)
![Arduino Cloud](https://img.shields.io/badge/Arduino_IoT_Cloud-00878F?style=for-the-badge&logo=arduino&logoColor=white)
![C++](https://img.shields.io/badge/C++-Arduino-00599C?style=for-the-badge&logo=cplusplus&logoColor=white)
![Estado](https://img.shields.io/badge/estado-funcional-2EA043?style=for-the-badge)
![Telemetría](https://img.shields.io/badge/telemetría-cada_5_s-8250DF?style=for-the-badge)

</div>

---

## 📋 Tabla de contenidos

- [Descripción](#-descripción)
- [Características](#-características)
- [Arquitectura](#-arquitectura)
- [Hardware](#-hardware)
- [Configuración en Arduino IoT Cloud](#️-configuración-en-arduino-iot-cloud)
- [Código fuente](#-código-fuente)
- [Instalación y puesta en marcha](#-instalación-y-puesta-en-marcha)
- [Salida esperada](#-salida-esperada)
- [Dashboard](#-dashboard-monitor-climalab)
- [Solución de problemas](#-solución-de-problemas)
- [Hoja de ruta](#️-hoja-de-ruta)
- [Estructura del repositorio](#-estructura-del-repositorio)

---

## 📖 Descripción

**ClimaLab-ESP32** es un sistema de telemetría IoT que captura datos ambientales (temperatura y humedad relativa) en un ESP32 y los publica **cada 5 segundos** en **Arduino IoT Cloud**, donde se visualizan en un dashboard en vivo con indicadores y un historial térmico.

Esta primera versión usa **telemetría simulada** con precisión decimal para validar la arquitectura de extremo a extremo —dispositivo → WiFi → nube → dashboard— antes de incorporar el sensor físico. Al estar desacoplada la fuente de datos, migrar a un **DHT11/DHT22** o a un **termistor NTC** solo requiere sustituir dos líneas de código.

> [!NOTE]
> Los valores mostrados en esta versión son **simulados**. El objetivo de esta etapa es demostrar el flujo completo de datos y la integración con la nube.

---

## ✨ Características

| | Funcionalidad |
|---|---|
| 📡 | Conexión WiFi gestionada automáticamente por la librería `ArduinoIoTCloud` |
| ⏱️ | Envío periódico no bloqueante cada **5 s** mediante `millis()` (sin `delay()` en el bucle) |
| ☁️ | Sincronización de variables con **Arduino IoT Cloud** (`ClimaLab_Thing`) |
| 📊 | Dashboard **Monitor ClimaLab** con gauge de temperatura e historial en modo **LIVE** |
| 🖥️ | Registro de valores por monitor serie a **115200 baudios** |
| 🧩 | Fuente de datos intercambiable: simulación → DHT11 / DHT22 / NTC |

---

## 🏗️ Arquitectura

```mermaid
flowchart LR
    A["🔢 Fuente de datos<br/>(simulada · random)"] --> B["ESP32-WROVER<br/>ClimaLab_ESP32"]
    B -- "WiFi · cada 5 s" --> C["☁️ Arduino IoT Cloud<br/>ClimaLab_Thing"]
    C --> D["📊 Dashboard<br/>Monitor ClimaLab"]
    B -. "USB-C · CH340<br/>115200 baudios" .-> E["💻 PC<br/>Monitor serie"]
    E -. "Arduino Cloud Agent<br/>(programación)" .-> B
```

**Flujo de datos:**

1. Cada 5 segundos el ESP32 genera un nuevo par de valores (temperatura y humedad).
2. Los asigna a las variables sincronizadas `temperatura` y `Humidity`.
3. `ArduinoCloud.update()` publica los cambios en `ClimaLab_Thing`.
4. El dashboard **Monitor ClimaLab** refleja los datos en tiempo real y los acumula en el historial.

---

## 🔧 Hardware

| Componente | Detalle |
|---|---|
| **Microcontrolador** | Freenove ESP32-WROVER CAM (configurado como `ESP32 Wrover Module`) |
| **Placa de extensión** | Freenove ESP32 GPIO Extension Board sobre protoboard |
| **Interfaz USB-Serie** | Conversor CH340 |
| **Cable** | USB-C **de datos** (no solo de carga) |
| **Velocidad serie** | 115200 baudios |
| **Sensor (v1)** | Telemetría simulada por software |
| **Sensor (próxima versión)** | DHT11 / DHT22 en **GPIO 14**, o termistor NTC |

### Conexión prevista para el sensor DHT (próxima versión)

```
 DHT11 / DHT22            ESP32-WROVER
 ┌────────────┐
 │ VCC  (1)   │──────────── 3V3
 │ DATA (2)   │──────┬───── GPIO 14
 │ NC   (3)   │      │
 │ GND  (4)   │──┐   └─[10 kΩ]── 3V3   (pull-up; muchos módulos ya lo incluyen)
 └────────────┘  └──────── GND
```

---

## ☁️ Configuración en Arduino IoT Cloud

### Dispositivo y Thing

| Elemento | Valor |
|---|---|
| Dispositivo | `ClimaLab_ESP32` (tipo *ESP32 Wrover Module*) |
| Thing | `ClimaLab_Thing` |
| Dashboard | `Monitor ClimaLab` |
| Herramienta de programación | Arduino Cloud Agent |

### Variables en la nube

| Variable | Tipo | Actualización | Uso en el dashboard |
|---|---|---|---|
| `temperatura` | Float (°C) | Periódica, cada 5 s | Gauge + Historial Térmico |
| `Humidity` | Relative Humidity (Float, %) | Periódica, cada 5 s | Historial |

> [!TIP]
> El archivo `thingProperties.h` lo **genera automáticamente** Arduino IoT Cloud a partir de la configuración del Thing (variables, credenciales WiFi y clave del dispositivo). No es necesario escribirlo a mano.

---

## 💻 Código fuente

Archivo principal: [`Untitled_nov23a.ino`](./Untitled_nov23a.ino)

```cpp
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
```

### Puntos clave del código

- **`initProperties()`** registra las variables definidas en el Thing.
- **`ArduinoCloud.begin(ArduinoIoTPreferredConnection)`** inicia la conexión WiFi y con la nube.
- **`setDebugMessageLevel(2)`** + **`printDebugInfo()`** muestran el estado de la conexión en el monitor serie.
- **Temporización no bloqueante:** se compara `millis()` con la última lectura, de modo que `ArduinoCloud.update()` se sigue ejecutando en cada vuelta del `loop()` y la conexión nunca se queda sin atender.
- **Precisión decimal:** `random(210, 240) / 10.0` produce valores de **21.0 a 23.9 °C** en pasos de 0.1; `random(450, 550) / 10.0` produce **45.0 a 54.9 %** (el límite superior de `random()` es exclusivo).
- **`onTemperaturaChange()`** es el *callback* que Arduino Cloud invoca si el valor de `temperatura` se modifica desde la nube (variable de lectura/escritura). En esta versión no requiere lógica.

---

## 🚀 Instalación y puesta en marcha

### Requisitos

- Cuenta en [Arduino Cloud](https://cloud.arduino.cc/)
- **Arduino Cloud Agent** instalado en el PC (Arduino Cloud ofrece descargarlo la primera vez que programas una placa)
- Driver **CH340** instalado (necesario para que el sistema reconozca el puerto serie)
- Red WiFi de **2.4 GHz** (el ESP32 no admite 5 GHz)

### Pasos

1. **Conectar la placa** por USB-C (cable de datos) y comprobar que aparece el puerto COM del CH340.
2. **Registrar el dispositivo** en Arduino Cloud → *Devices* → *Add* → *Third party device* → *ESP32* → `ESP32 Wrover Module`, con el nombre `ClimaLab_ESP32`. Guardar el **Device ID** y la **Secret Key**.
3. **Crear el Thing** `ClimaLab_Thing`, asociarlo al dispositivo y añadir las variables:
   - `temperatura` → Float
   - `Humidity` → Relative Humidity
4. **Configurar la red** en *Network*: SSID, contraseña WiFi y Secret Key del dispositivo.
5. **Cargar el sketch** desde la pestaña *Sketch* del Thing con el código de este repositorio y pulsar **Upload** (el Arduino Cloud Agent se encarga de la programación).
6. **Abrir el monitor serie** a **115200 baudios** para verificar la conexión y los valores.
7. **Crear el dashboard** `Monitor ClimaLab` y enlazar los widgets a las variables del Thing.

---

## 🖨️ Salida esperada

En el monitor serie (115200 baudios), tras la conexión con la nube, aparece una línea cada 5 segundos:

<p align="center">
  <img src="docs/img/monitor-serie.png" alt="Monitor serie de Arduino Cloud: ClimaLab_ESP32 en COM8 a 115200 baudios mostrando temperatura y humedad simuladas" width="80%">
</p>
<p align="center"><em>Monitor serie de Arduino Cloud con el dispositivo <code>ClimaLab_ESP32</code> en <code>COM8</code> a 115200 baudios.</em></p>

```
Temperatura (simulada): 22.20 °C | Humedad (simulada): 52.50 %
Temperatura (simulada): 22.60 °C | Humedad (simulada): 48.70 %
Temperatura (simulada): 21.60 °C | Humedad (simulada): 52.50 %
```

*(Los valores cambian en cada ejecución.)*

---

## 📊 Dashboard: Monitor ClimaLab

| Widget | Variable | Descripción |
|---|---|---|
| **Gauge** | `temperatura` | Temperatura actual en °C |
| **Chart — Historial Térmico** | `temperatura` | Evolución en el tiempo, en modo **LIVE** |

<p align="center">
  <img src="docs/img/dashboard-monitor-climalab.png" alt="Dashboard Monitor ClimaLab: gauge de temperatura (21.1 °C) e Historial Térmico en modo LIVE" width="100%">
</p>
<p align="center"><em>Dashboard <strong>Monitor ClimaLab</strong> en vivo: gauge de temperatura (escala 0–50 °C) e Historial Térmico en modo LIVE con lecturas cada 5 s.</em></p>

### Sketch en el editor de Arduino Cloud

<p align="center">
  <img src="docs/img/arduino-cloud-sketch.webp" alt="Editor de Arduino Cloud con el sketch Untitled_nov23a.ino del Thing ClimaLab_Thing" width="100%">
</p>
<p align="center"><em>Thing <code>ClimaLab_Thing</code> con el dispositivo <code>ClimaLab_ESP32 - ESP32 Wrover Module</code> y el sketch <code>Untitled_nov23a.ino</code>.</em></p>

---

## 🩺 Solución de problemas

| Síntoma | Causa probable | Solución |
|---|---|---|
| No aparece el puerto COM | Falta el driver CH340 o el cable solo carga | Instalar el driver CH340 y usar un cable USB-C de datos |
| El Agent no detecta la placa | Arduino Cloud Agent detenido | Iniciar el Agent y recargar la página de Arduino Cloud |
| Caracteres ilegibles en el monitor serie | Velocidad incorrecta | Seleccionar **115200 baudios** |
| El dispositivo no se conecta a la nube | Red de 5 GHz, credenciales o Secret Key incorrectas | Usar WiFi de 2.4 GHz y revisar la pestaña *Network* del Thing |
| Falla la subida del sketch | La placa no entra en modo programación | Mantener pulsado **BOOT** al iniciar la carga |

---

## 🗺️ Hoja de ruta

- [x] Conexión ESP32 ↔ Arduino IoT Cloud
- [x] Variables sincronizadas `temperatura` y `Humidity`
- [x] Envío periódico no bloqueante cada 5 s
- [x] Dashboard con gauge e historial térmico en vivo
- [ ] Sustituir la simulación por un sensor **DHT11 / DHT22** en GPIO 14
- [ ] Alternativa con **termistor NTC** (lectura analógica + ecuación Beta)
- [ ] Widget de humedad en el dashboard
- [ ] Validación de lecturas (descartar `NaN` del sensor)
- [ ] Alertas por umbral de temperatura

### Migración al sensor DHT (adelanto)

```cpp
#include <DHT.h>
DHT dht(14, DHT22);   // o DHT11

// en setup():
dht.begin();

// en loop(), sustituyendo las dos líneas de random():
float t = dht.readTemperature();
float h = dht.readHumidity();
if (!isnan(t) && !isnan(h)) {
  temperatura = t;
  Humidity = h;
}
```

---

## 📁 Estructura del repositorio

```
ClimaLab-ESP32/
├── Untitled_nov23a.ino          # Sketch principal
├── thingProperties.h            # Variables del Thing (equivalente al generado por Arduino IoT Cloud)
├── arduino_secrets.example.h    # Plantilla de credenciales → copiar como arduino_secrets.h
├── .gitignore                   # Excluye arduino_secrets.h
├── docs/
│   └── img/                     # Capturas del dashboard, del editor y del monitor serie
└── README.md
```

> [!WARNING]
> `arduino_secrets.h` contiene el SSID, la contraseña WiFi y la **Secret Key** del dispositivo. Está en `.gitignore`: nunca lo subas al repositorio.

### Compilar fuera de Arduino Cloud (opcional)

Si prefieres el Arduino IDE local en lugar del editor web:

1. Copia `arduino_secrets.example.h` como `arduino_secrets.h` y rellena tus datos.
2. Instala las librerías **ArduinoIoTCloud** y **Arduino_ConnectionHandler** desde el gestor de librerías.
3. Selecciona la placa `ESP32 Wrover Module`, el puerto COM del CH340 y sube el sketch.

---

## 💻 Autoría

**Lu Pinheiro** · [GitHub @LucPinheiro](https://github.com/LucPinheiro)

---

<div align="center">

Hecho con ESP32 y Arduino IoT Cloud · Parte del portafolio **esp32-cloud-sensors-portfolio**

</div>
