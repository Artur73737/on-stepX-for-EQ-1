// -------------------------------------------------------------------------------------------------
// Pin map for OnStep MaxESP Version 3.x adapted for ESP32-S3 (ESP32-S3 WROOM-1)
#pragma once

#if defined(CONFIG_IDF_TARGET_ESP32S3) || defined(ESP32)

// Serial0: RX Pin GPIO44, TX Pin GPIO43 (directly to USB CDC/JTAG)
// Serial1: Directly assignable to any GPIO
// Serial2: Directly assignable to any GPIO

#if SERIAL_A_BAUD_DEFAULT != OFF
  #define SERIAL_A              Serial
#endif
#if SERIAL_B_BAUD_DEFAULT != OFF
  #define SERIAL_B              Serial2
  #define SERIAL_B_RX           16               // RX for Serial2
  #define SERIAL_B_TX           15               // TX for Serial2
#endif

// Use the following settings for any TMC UART driver (TMC2209) that may be present
#if defined(STEP_DIR_TMC_UART_PRESENT) || defined(SERVO_TMC2209_PRESENT)
  #define DRIVER_TMC_STEPPER                       // Use TMCStepper library (modern, not legacy)
  #define SERIAL_TMC_HARDWARE_UART                 // ESP32-S3 MUST use hardware serial (no SoftwareSerial support)
  #define SERIAL_TMC          Serial1              // Use a single hardware serial port to up to four drivers
  #define SERIAL_TMC_BAUD     460800               // Baud rate
  #define SERIAL_TMC_RX       17                   // Receiving data (safe GPIO on ESP32-S3)
  #define SERIAL_TMC_TX       18                   // Transmit data (safe GPIO on ESP32-S3)
  #define SERIAL_TMC_ADDRESS_MAP(x) ((x==4)?2 : x) // Axis1(0) is 0, Axis2(1) is 1, Axis3(2) is 2, Axis4(3) is 3, Axis5(4) is 2
#endif

// I2C pins for ESP32-S3 (default I2C)
#ifndef I2C_SDA_PIN
  #define I2C_SDA_PIN           21               // SDA - safe on ESP32-S3
#endif
#ifndef I2C_SCL_PIN
  #define I2C_SCL_PIN           47               // SCL - safe on ESP32-S3
#endif

// The multi-purpose pins (Aux3..Aux8 can be analog pwm/dac if supported)
#define AUX2_PIN                4                // ESP8266 RST control, or MISO for Axis1&2, or Axis4 EN support
#define AUX3_PIN                21               // Home SW for Axis1, or I2C SDA
#define AUX4_PIN                47               // Home SW for Axis2, or I2C SCL (changed from 22)
#define AUX7_PIN                10               // Limit SW, PPS, etc. (changed from 39)
#define AUX8_PIN                48               // 1-Wire, Status LED, Reticle LED, Tone, etc. (RGB LED on DevKit)

// Misc. pins
#ifndef ONE_WIRE_PIN
  #define ONE_WIRE_PIN          AUX8_PIN         // Default Pin for OneWire bus
#endif
#define ADDON_GPIO0_PIN         6                // ESP8266 GPIO0 (changed from 26)
#ifndef ADDON_RESET_PIN
  #define ADDON_RESET_PIN       AUX2_PIN         // ESP8266 RST
#endif

// The PEC index sense is a logic level input, resets the PEC index on rising edge then waits for 60 seconds before allowing another reset
#ifndef PEC_SENSE_PIN
  #define PEC_SENSE_PIN         11               // PEC Sense, analog or digital (changed from 36)
#endif

// The status LED is a two wire jumper with a 2k resistor in series to limit the current to the LED
#ifndef STATUS_LED_PIN
  #define STATUS_LED_PIN        AUX8_PIN         // Default LED Cathode (-) - GPIO48 is RGB on DevKit
#endif
#define MOUNT_LED_PIN           STATUS_LED_PIN   // Default LED Cathode (-)
#ifndef RETICLE_LED_PIN 
  #define RETICLE_LED_PIN       STATUS_LED_PIN   // Default LED Cathode (-)
#endif

// For a piezo buzzer
#ifndef STATUS_BUZZER_PIN
  #define STATUS_BUZZER_PIN     AUX8_PIN         // Tone
#endif

// The PPS pin is a 3.3V logic input, OnStep measures time between rising edges and adjusts the internal sidereal clock frequency
#ifndef PPS_SENSE_PIN
  #define PPS_SENSE_PIN         AUX7_PIN         // PPS time source, GPS for example
#endif

// The limit switch sense is a logic level input normally pull high (2k resistor,) shorted to ground it stops gotos/tracking
#ifndef LIMIT_SENSE_PIN
  #define LIMIT_SENSE_PIN       AUX7_PIN
#endif

#define SHARED_DIRECTION_PINS                    // Hint that the direction pins are shared
#define SHARED_ENABLE_PIN       12               // Hint that the enable pins are shared (safe on ESP32-S3)

// Axis1 RA/Azm step/dir driver
#define AXIS1_ENABLE_PIN        SHARED           // Shared enable
#define AXIS1_M0_PIN            13               // SPI MOSI (safe on ESP32-S3)
#define AXIS1_M1_PIN            14               // SPI SCK (safe on ESP32-S3)
#define AXIS1_M2_PIN            18               // SPI CS (UART TX) - changed from 23
#if AXIS4_POWER_DOWN != ON
  #define AXIS1_M3_PIN          AUX2_PIN         // SPI MISO (UART RX)
#endif
#define AXIS1_STEP_PIN          1                // Step RA (changed from 18, avoiding conflicts)
#define AXIS1_DIR_PIN           2                // Dir RA (changed from 0, GPIO0 is strapping pin)
#ifndef AXIS1_SENSE_HOME_PIN
  #define AXIS1_SENSE_HOME_PIN  AUX3_PIN
#endif

// Axis2 Dec/Alt step/dir driver
#define AXIS2_ENABLE_PIN        SHARED
#define AXIS2_M0_PIN            13               // SPI MOSI
#define AXIS2_M1_PIN            14               // SPI SCK
#define AXIS2_M2_PIN            5                // SPI CS (UART TX)
#if AXIS4_POWER_DOWN != ON
  #define AXIS2_M3_PIN          AUX2_PIN         // SPI MISO (UART RX)
#endif
#define AXIS2_STEP_PIN          3                // Step DEC (changed from 27, doesn't exist on S3)
#define AXIS2_DIR_PIN           6                // Dir DEC (changed from 26, doesn't exist on S3)
#ifndef AXIS2_SENSE_HOME_PIN
  #define AXIS2_SENSE_HOME_PIN  AUX4_PIN
#endif

// For rotator stepper driver
#define AXIS3_ENABLE_PIN        OFF              // No enable pin control (always enabled)
#define AXIS3_M0_PIN            OFF              // SPI MOSI
#define AXIS3_M1_PIN            OFF              // SPI SCK
#define AXIS3_M2_PIN            OFF              // SPI CS (UART TX)
#define AXIS3_M3_PIN            OFF              // SPI MISO (UART RX)
#define AXIS3_STEP_PIN          7                // Step Rotator (changed from 2, strapping pin)
#define AXIS3_DIR_PIN           8                // Dir Rotator (changed from 15)

// For focuser1 stepper driver
#if !defined(SERIAL_TMC_HARDWARE_UART) && AXIS4_POWER_DOWN == ON
  #define AXIS4_ENABLE_PIN      AUX2_PIN
#endif
#define AXIS4_M0_PIN            OFF              // SPI MOSI
#define AXIS4_M1_PIN            OFF              // SPI SCK
#define AXIS4_M2_PIN            OFF              // SPI CS (UART TX)
#define AXIS4_M3_PIN            OFF              // SPI MISO (UART RX)
#define AXIS4_STEP_PIN          9                // Step Focuser1 (changed from 19, USB on S3!)
#define AXIS4_DIR_PIN           8                // Dir Focuser1 (shared with AXIS3)

// For focuser2 stepper driver
#define AXIS5_ENABLE_PIN        OFF              // No enable pin control (always enabled)
#define AXIS5_M0_PIN            OFF              // SPI MOSI
#define AXIS5_M1_PIN            OFF              // SPI SCK
#define AXIS5_M2_PIN            OFF              // SPI CS (UART TX)
#define AXIS5_M3_PIN            OFF              // SPI MISO (UART RX)
#define AXIS5_STEP_PIN          7                // Step Focuser2 (shared with AXIS3)
#define AXIS5_DIR_PIN           8                // Dir Focuser2 (shared with AXIS3)

// ST4 interface - ALL changed from non-existent GPIOs on ESP32-S3
#define ST4_RA_W_PIN            38               // ST4 RA- West (changed from 34)
#define ST4_DEC_S_PIN           39               // ST4 DE- South (changed from 32)
#define ST4_DEC_N_PIN           40               // ST4 DE+ North (changed from 33)
#define ST4_RA_E_PIN            41               // ST4 RA+ East (changed from 35)

#else
#error "Wrong processor for this configuration!"

#endif
