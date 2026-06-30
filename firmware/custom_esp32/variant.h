#pragma once

// Hardware: ESP32-WROOM-32D + LX1278 (SX1278 clone)
// No screen, no GPS

// Disable screen BEFORE architecture.h sets its defaults
#define HAS_SCREEN 0
#define HAS_GPS 0

// Tell Meshtastic to exclude screen code paths entirely (valor 1 requerido por MotionSensor.h)
#define MESHTASTIC_EXCLUDE_SCREEN 1

// Use DIY_V1 hardware model (generic ESP32 + SX1278)
#define DIY_V1

// Boot button (GPIO0 on ESP32-WROOM)
#define BUTTON_PIN 0
#define BUTTON_NEED_PULLUP

// Battery voltage via voltage divider on GPIO35 (ADC1_CH7)
#define BATTERY_PIN 35
#define ADC_CHANNEL ADC1_GPIO35_CHANNEL
#define ADC_MULTIPLIER 2.0

// LoRa SPI pins
// These match the architecture.h defaults but are explicit here for clarity
#define LORA_SCK  5
#define LORA_MISO 19
#define LORA_MOSI 27
#define LORA_CS   18

// LX1278 / SX1278 control pins (RF95 family)
// RF95Configuration.h maps: RF95_IRQ=LORA_DIO0, RF95_RESET=LORA_RESET, RF95_DIO1=LORA_DIO1
#define LORA_RESET 14
#define LORA_DIO0  26   // DIO0 = main interrupt (RxDone / TxDone)
#define LORA_DIO1  -1   // DIO1 not connected
