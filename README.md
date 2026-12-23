# Arduino — laboratorios y proyectos (microcontroladores)

Colección de sketches de un curso de microcontroladores: semáforos con peatones, RF 433 MHz, sensores DHT, LCD, RTC, motores paso a paso, displays de 7 segmentos e interrupciones.

**Estado de compilación:** los **29 sketches** compilan con `arduino-cli` (AVR core 1.8.8), placa **Arduino Uno** o **Mega 2560** según la tabla. Verificación: `./scripts/compile-all.sh`.

## Requisitos

- [Arduino IDE 2.x](https://www.arduino.cc/en/software) **o** [arduino-cli](https://arduino.github.io/arduino-cli/)
- Placas probadas en código: **Uno** y **Mega 2560** (muchos pines alto — p. ej. `35`, `43` — son de Mega)
- Hardware típico: LEDs, botones, módulos RF 433 MHz (emisor/receptor), DHT11, LCD 16×2, DS1307, driver motor paso a paso, display 7 segmentos

### arduino-cli (recomendado para CI local)

```bash
brew install arduino-cli
cd /ruta/a/este/repo
arduino-cli core install arduino:avr
./scripts/compile-all.sh
```

El archivo `arduino-cli.yaml` apunta `directories.user` a la raíz del repo para que `libraries/` se resuelva automáticamente. Si clonas en otra máquina, edita esa ruta o ejecuta `arduino-cli config init` aquí.

## Estructura

```
├── libraries/          # Dependencias vendidas + Library Manager (RadioHead, DHT, etc.)
├── scripts/
│   └── compile-all.sh
├── proyecto_Emisor/    # Proyecto principal RF + DHT (par con proyecto_Receptor)
├── proyecto_Receptor/
└── …                   # Un sketch por carpeta (nombre = carpeta)
```

## Qué hace cada sketch

| Carpeta | Placa | Qué hace |
|--------|-------|----------|
| **proyecto_Emisor** | Uno | Lee **DHT11** (pin 13), arma cadena `humedad,temperatura` y la envía por **RF 433 MHz** (RadioHead `RH_ASK`) cada ~4 s. |
| **proyecto_Receptor** | Uno | Recibe el paquete RF, separa humedad/temperatura y lo imprime en **Serial** (9600 baud). |
| **senderexample** | Uno | Igual que `proyecto_Emisor` pero con pausa de **20 s** entre envíos (variante de prueba). |
| **receptorexample** | Uno | Igual que `proyecto_Receptor`. |
| **emisor** | Uno | Tutorial RF: envía el texto `"Hola desde lejos!"` cada 1 s (bitwiseAr / RadioHead). |
| **receptor** | Uno | Tutorial RF: imprime en Serial lo recibido. |
| **ejemplo_sender_project** | Uno | Copia del emisor tutorial (`"Hola desde lejos!"`). |
| **prueba** | Uno | RF mínimo: envía `"hola"` cada 1 s. |
| **prueba_receiver** | Uno | RF mínimo: imprime mensajes recibidos en Serial. |
| **transmisor_ejemplo** | Uno | **VirtualWire** + DHT11: concatena humedad y temperatura y transmite (pin TX 9, power 8). |
| **proyectofinalmicro** | Uno | **VirtualWire receptor**: muestra tiempo desde arranque y dígitos de temperatura recibidos (supone payload numérico). |
| **humetyand_temperature** | Uno | **DHT11** en LCD 16×2 (pines LCD 8,9,4,5,6,7): muestra temp (°C) y humedad. |
| **time** | Uno | **RTC DS1307** (I2C): imprime fecha/hora en Serial con librería Time. |
| **lab5** | Mega | **PWM** en pin 13, duty cycle en **LCD**; interrupciones en pines 18 y 20 fuerzan PWM min/max. |
| **lab6** | Uno | **Motor paso a paso** (4 fases, pines 3–6): comandos Serial `cw`, `ccw`, `stp` + número de pasos. |
| **lab7** | Uno | Semáforo simple según **LDR** en A0 (rojo/amarillo/verde por umbrales). |
| **sketch_may09a** | Uno | Motor paso a paso con librería `Stepper` (4095 pasos por vuelta, giro antihorario en loop). |
| **sketch_apr15a** | Uno | **ISR**: botón con `INPUT_PULLUP` en pin 2 togglea LED 13. |
| **sevensegmentgithnubyoutube** | Uno | Contador en display **4 dígitos 7 segmentos** (lib SevSeg, pinout OpenSegment). |
| **sketch_apr11a** | Mega | Un dígito 7 segmentos: recorre 0–9 y punto decimal (pines 32–46). |
| **sketch_mar31a** | Mega | Display 7 segmentos **multiplexado 2 dígitos** (cuenta 0–99). |
| **sketch_mar30a** | Mega | Mini semáforo: botón peatón en pin 48 cambia secuencia verde → ámbar → rojo + cruce. |
| **codigodadoporelprofesor** | Mega | Semáforo **una intersección** con botón peatón e interrupción; lógica `goto` para abortar fases. |
| **sketch_apr13a** | Mega | **Dos semáforos** coordinados + peatones independientes (ISR en INT0/INT1). |
| **sketch_apr14a** | Mega | Variante de dos semáforos con funciones `led_set_*` (iteración del diseño). |
| **CODIGOHERIDEL** | Mega | Dos semáforos + botones; versión compañera de iteración (revisa pines vs tu cableado). |
| **arduinotrafficklight_withpedestrian** | Mega | Dos calles (B/A), botones peatones 28/30, luces cruce 26/47; secuencia larga en Serial. |
| **pruebattatch** | Mega | ISR: botón 28 enciende/apaga LED 26. |
| **pruebattatch2** | Mega | Prototipo semáforo doble con botón “start” pin 7; ISR en pin 2 (lógica peatón incompleta en `blink`). |

## Proyecto principal (RF + ambiente)

1. Flashea **proyecto_Emisor** en el nodo con DHT11 + transmisor 433 MHz.
2. Flashea **proyecto_Receptor** en el nodo con receptor + USB a la PC.
3. Abre el monitor serie a **9600 baud**.

Formato over-the-air: `humedad,temperatura` (texto ASCII).

> **Nota de código:** en el emisor, `static char *msg = stringHumidTemp.c_str()` reutiliza buffer de `String` de Arduino; funciona en la práctica del curso pero es frágil. Para producción, usa buffer `char[]` fijo o `snprintf`.

## Publicar en GitHub

```bash
cd "/Users/geanperez/Downloads/Arduino"   # o tu ruta clonada
git init
git add .
git commit -m "Initial commit: micro labs and RF weather sketches"
gh repo create arduino-micro-labs --public --source=. --remote=origin --push
```

Ajusta el nombre del repo (`arduino-micro-labs`) al que quieras en tu cuenta. Si ya tienes remoto:

```bash
git remote add origin git@github.com:GeanPerez/TU-REPO.git
git push -u origin main
```

## Licencia

- Tus sketches y organización del repo: **MIT** (`LICENSE`).
- Librerías en `libraries/`: ver `THIRD_PARTY.md`.

## Autor

Gean C. Perez Gil — trabajo de laboratorio / proyecto académico. Mezcla código propio, ejercicios de clase y ejemplos de tutorial citados en los `.ino` y en `THIRD_PARTY.md`.