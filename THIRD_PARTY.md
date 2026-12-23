# Librerías de terceros (`libraries/`)

Estos sketches usan código con licencias propias. Las carpetas bajo `libraries/` se incluyen para reproducir el entorno del curso; muchas también están en el **Library Manager** de Arduino IDE.

| Carpeta | Uso principal en el repo | Licencia / autor |
|--------|---------------------------|------------------|
| [RadioHead](https://www.airspayce.com/mikem/arduino/RadioHead/) | RF 433 MHz (`RH_ASK`) | GPL / Mike McCauley |
| [VirtualWire](https://www.airspayce.com/mikem/arduino/VirtualWire/) | RF alternativo | GPL / Mike McCauley |
| [DHTLib](https://github.com/RobTillaart/DHTlib) | Sensor DHT11 (`dht.h`) | MIT / Rob Tillaart |
| DHT_sensor_library* | Variantes Adafruit DHT | Ver `license.txt` en cada carpeta |
| [Time](https://github.com/PaulStoffregen/Time) | RTC + `TimeLib` | Ver `Readme.md` |
| DS1307RTC | Módulo DS1307 | Ver `library.properties` |
| LiquidCrystal, Stepper | LCD y motor paso a paso | Arduino LGPL |
| [SevSeg](https://github.com/DeanIsMe/SevSeg) | Display 7 segmentos | Apache 2.0 |
| Adafruit-GFX / ST7735 / BusIO / Unified Sensor | Display TFT (incluidos por si acaso) | Ver cada librería |

Sketches de tutorial con crédito explícito:

- `emisor/`, `receptor/`, `ejemplo_sender_project/` — basados en bitwiseAr (curso *Arduino desde cero en Español*, cap. 46).
- `sevensegmentgithnubyoutube/` — ejemplo SparkFun / Beerware (Nathan Seidle, Dean Reading).

No reclames autoría sobre esas porciones; este repo es principalmente trabajo de laboratorio y proyecto de microcontroladores.