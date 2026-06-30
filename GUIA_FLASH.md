# Guía: Flash y prueba de Meshtastic en ESP32-WROOM-32D + LX1278

## Prerequisitos

- ESP32-WROOM-32D conectado al LX1278 según el cableado de abajo
- ESP32 conectado a la PC por USB
- PlatformIO instalado (`~/.platformio/penv/bin/pio`)
- App **Meshtastic** instalada en el celular (Android o iOS)

## Cableado (recordatorio)

| ESP32 Pin | LX1278 Pin |
|-----------|------------|
| GPIO5     | SCK        |
| GPIO19    | MISO       |
| GPIO27    | MOSI       |
| GPIO18    | NSS / CS   |
| GPIO14    | RST        |
| GPIO26    | DIO0       |
| **3.3V**  | VCC        |
| GND       | GND        |

> DIO1, DIO2, DIO3, DIO4, DIO5 del LX1278 quedan sin conectar.

---

## Paso 1 — Compilar el firmware

Desde la raíz del repositorio:

```bash
cd ~/all-teo/meshtastic_ESP-32
~/.platformio/penv/bin/pio run -e custom_esp32_noscreen
```

Si todo está bien, al final aparece:
```
[SUCCESS] Took X.XX seconds
```

Si hay errores de librería (RadioLib, nanopb, etc.), ver sección **Troubleshooting** al final.

---

## Paso 2 — Borrar la flash del ESP32

Recomendado antes del primer flash para evitar datos basura de firmwares anteriores:

```bash
~/.platformio/penv/bin/pio run -e custom_esp32_noscreen --target erase
```

---

## Paso 3 — Flashear el firmware

```bash
~/.platformio/penv/bin/pio run -e custom_esp32_noscreen --target upload
```

Si el puerto no se detecta automáticamente, identificá el puerto y agregalo:

```bash
# Ver qué puerto es el ESP32
ls /dev/ttyUSB* /dev/ttyACM*

# Flashear con puerto explícito
~/.platformio/penv/bin/pio run -e custom_esp32_noscreen --target upload --upload-port /dev/ttyUSB0
```

---

## Paso 4 — Verificar el boot por serial

Abrí el monitor serial para ver que el ESP32 arranca correctamente:

```bash
~/.platformio/penv/bin/pio device monitor -b 115200
```

Deberías ver algo así en los primeros segundos:

```
//\ E S H T /\ S T / C
INFO  | Meshtastic firmware version 2.5.0.0
INFO  | S:B:...
INFO  | No I2C devices found
INFO  | SPI.begin(SCK=5, MISO=19, MOSI=27, NSS=18)
INFO  | RF95 init success          ← esto confirma que el LX1278 fue detectado
INFO  | LoRA bitrate = X bytes / sec
```

> Si ves `No RF95 radio` en lugar de `RF95 init success`, revisá el cableado SPI y el pin RST/DIO0.

Salís del monitor con `Ctrl+C`.

---

## Paso 5 — Configurar desde la app Meshtastic

1. Activá Bluetooth en tu celular
2. Abrí la app Meshtastic
3. Tocá el `+` para agregar dispositivo → debería aparecer `Meshtastic_XXXX`
4. Conectate

### Configuración mínima recomendada

Una vez conectado, entrá a **Configuración → Radio → LoRa**:

| Campo   | Valor          |
|---------|----------------|
| Región  | **ANZ** (915 MHz, válido para Argentina) |
| Preset  | Long Fast (buena distancia, velocidad moderada) |

Guardá y el dispositivo se reinicia automáticamente.

---

## Paso 6 — Verificar que el radio está transmitiendo

### Opción A — Con un solo dispositivo
En la app, andá a **Configuración → Radio → LoRa → Send Test Packet**.
En el monitor serial deberías ver `TX` seguido de `TX done`.

### Opción B — Con dos dispositivos
Si tenés un segundo nodo Meshtastic cerca (puede ser otro ESP32 o cualquier hardware compatible), la app muestra los nodos detectados en la pantalla principal.

### Opción C — Monitor serial
```bash
~/.platformio/penv/bin/pio device monitor -b 115200
```
Cualquier transmisión o recepción aparece en el log.

---

## Troubleshooting

### El ESP32 no aparece como puerto USB
- En Linux puede que falte permisos: `sudo usermod -a -G dialout $USER` (requiere logout)
- Revisá que el cable USB soporte datos (no solo carga)

### Error de compilación: `RadioLib` no encontrado o versión incorrecta
Editá `platformio.ini` y cambiá la línea de RadioLib por la versión de Meshtastic:
```ini
https://github.com/meshtastic/RadioLib/archive/refs/heads/meshtastic.zip
```

### Error de compilación: `pb.h` no encontrado
Cambiá en `platformio.ini`:
```ini
nanopb/Nanopb @ ~0.4.8
```
por:
```ini
https://github.com/nanopb/nanopb/archive/0.4.8.zip
```

### `No RF95 radio` en el log de boot
1. Verificar cableado — sobre todo NSS (GPIO18) y SCK (GPIO5)
2. Verificar que el LX1278 está alimentado con **3.3V** (no 5V)
3. Verificar que la antena está conectada al LX1278 antes de transmitir

### El dispositivo no aparece por Bluetooth
- Esperá 10-15 segundos después del boot
- Si no aparece, reiniciá el ESP32 (botón EN o cortar y reponer alimentación)
- La app a veces necesita que "olvides" el dispositivo anterior si ya hubo un emparejamiento fallido
