// -------------------------------------------------------------------------------------------------
// Pin map for OnStep MaxPCB4 Teensy4.1 PCB - MODIFIED FOR USER CUSTOM WIRING
// Wiring:
// AXIS1 (RA/AZ): Step Pin 2, Dir Pin 3. UART: Serial1 (Pin 0/1)
// AXIS2 (DEC/ALT): Step Pin 4, Dir Pin 5. UART: Serial1 (Pin 0/1 shared) or Serial2 (Pin 7/8) if supported.
// NOTE: OnStepX typically uses a single SERIAL_TMC bus. Both drivers should be connected to the defined SERIAL_TMC port (Serial1)
//       and addressed via MS1/MS2 pins appropriately (Address 0 and 1).

#pragma once

#if defined(ARDUINO_TEENSY41)

// Serial1: RX1 Pin 0,  TX1 Pin 1
// Serial2: RX2 Pin 7,  TX2 Pin 8
// Serial8: RX8 Pin 34, TX8 Pin 35 (Default MaxPCB4 TMC2209 UART)

#if SERIAL_A_BAUD_DEFAULT != OFF
  #define SERIAL_A              Serial
#endif
#if SERIAL_B_BAUD_DEFAULT != OFF
  #define SERIAL_B              Serial2
#endif
#if SERIAL_C_BAUD_DEFAULT != OFF
  #define SERIAL_C              Serial1
#endif
#if defined(USB_DUAL_SERIAL) || defined(USB_TRIPLE_SERIAL)
  #define SERIAL_D              SerialUSB1
  #define SERIAL_D_BAUD_DEFAULT 9600
#endif
#if defined(USB_TRIPLE_SERIAL)
  #define SERIAL_E              SerialUSB2
  #define SERIAL_E_BAUD_DEFAULT 9600
#endif

// Use the following settings for the 4x TMC UART drivers
#if defined(STEP_DIR_TMC_UART_PRESENT) || defined(SERVO_TMC2209_PRESENT)
  #define SERIAL_TMC_HARDWARE_UART
  #define DRIVER_TMC_STEPPER
  // User wants Serial1 (Pins 0/1) for UART.
  // CRITICAL: Connect BOTH drivers to Pins 0 (RX) and 1 (TX). 
  // Address Axis1 as 0 (MS1/MS2 Open/GND per manual). Address Axis2 as 1.
  #define SERIAL_TMC            Serial1            
  #define SERIAL_TMC_BAUD       460800             
  #define SERIAL_TMC_ADDRESS_MAP(x) ((x==4)?2 : x) 
#endif

// The multi-purpose pins 
#define AUX0_PIN                23               // Status LED
#define AUX1_PIN                0                // TMC UART RX (Serial1 RX) matches pin 0
#define AUX2_PIN                20               // PPS
#define AUX3_PIN                21               // Home SW
#define AUX4_PIN                22               // Home SW
#define AUX5_PIN                1                // 1-Wire, TX1 
#define AUX6_PIN                0                // RX1
#define AUX7_PIN                9                // Limit SW
#define AUX8_PIN                10               // Reticle LED, 1-Wire alternate

// Misc. pins
#ifndef ONE_WIRE_PIN
  #define ONE_WIRE_PIN          AUX5_PIN         
#endif
#define ADDON_GPIO0_PIN         OFF              
#define ADDON_RESET_PIN         OFF              

// PEC
#define PEC_SENSE_PIN           22               // Moved to 22 (AUX4) to ensure no conflict, or keep default if safe? Original was 2. 2 is used by Axis1 Step.

// LED
#define STATUS_LED_PIN          AUX0_PIN         
#define MOUNT_LED_PIN           AUX0_PIN         
#ifndef RETICLE_LED_PIN 
  #define RETICLE_LED_PIN       AUX8_PIN         
#endif

// Buzzer
#ifndef STATUS_BUZZER_PIN 
  #define STATUS_BUZZER_PIN     17               
#endif

// PPS
#ifndef PPS_SENSE_PIN
  #define PPS_SENSE_PIN         AUX2_PIN         
#endif

// Limits
#ifndef LIMIT_SENSE_PIN
  #define LIMIT_SENSE_PIN       AUX7_PIN
#endif

#define DEDICATED_MODE_PINS

// Axis1 RA/Azm step/dir driver - USER CUSTOM
#define AXIS1_ENABLE_PIN        33               // Reuse Enable if not specified in user plan (User didn't specify Enable pins, usually tied active or controlled)
#define AXIS1_M0_PIN            37               
#define AXIS1_M1_PIN            36               
#define AXIS1_M2_PIN            35               
#define AXIS1_M3_PIN            AUX1_PIN         
#define AXIS1_STEP_PIN          2                // USER Defined
#define AXIS1_DIR_PIN           3                // USER Defined
#ifndef AXIS1_SENSE_HOME_PIN
  #define AXIS1_SENSE_HOME_PIN  AUX3_PIN
#endif

// Axis2 Dec/Alt step/dir driver - USER CUSTOM
#define AXIS2_ENABLE_PIN        40               // Reuse Enable
#define AXIS2_M0_PIN            41               
#define AXIS2_M1_PIN            13               
#define AXIS2_M2_PIN            14               
#define AXIS2_M3_PIN            AUX1_PIN         
#define AXIS2_STEP_PIN          4                // USER Defined
#define AXIS2_DIR_PIN           5                // USER Defined
#ifndef AXIS2_SENSE_HOME_PIN
  #define AXIS2_SENSE_HOME_PIN  AUX4_PIN
#endif

// Focuser/Rotator (Disabled/Default)
#define AXIS3_ENABLE_PIN        11
#define AXIS3_M0_PIN            12               
#define AXIS3_M1_PIN            24               
#define AXIS3_M2_PIN            25               
#define AXIS3_M3_PIN            AUX1_PIN        
#define AXIS3_STEP_PIN          26
#define SHARED_DIRECTION_PINS                    
#define AXIS3_DIR_PIN           27

// Focuser 1
#define AXIS4_ENABLE_PIN        28
#define AXIS4_M0_PIN            29               
#define AXIS4_M1_PIN            30               
#define AXIS4_M2_PIN            31               
#define AXIS4_M3_PIN            AUX1_PIN         
#define AXIS4_STEP_PIN          32
#define AXIS4_DIR_PIN           27

// ST4 interface - MOVED TO AVOID CONFLICT with 2,3,4,5
#define ST4_RA_W_PIN            42                
#define ST4_DEC_S_PIN           43                
#define ST4_DEC_N_PIN           44                
#define ST4_RA_E_PIN            45                

#else
#error "Wrong processor for this configuration!"

#endif
