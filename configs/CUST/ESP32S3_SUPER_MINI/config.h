/*
 * This file is part of Betaflight.
 *
 * Betaflight is free software. You can redistribute this software
 * and/or modify this software under the terms of the GNU General
 * Public License as published by the Free Software Foundation,
 * either version 3 of the License, or (at your option) any later
 * version.
 *
 * Betaflight is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 *
 * See the GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public
 * License along with this software.
 *
 * If not, see <http://www.gnu.org/licenses/>.
 */


#pragma once

// ---------------------------------------------------------------------------
// ESP32S3_SUPER_MINI - generic "ESP32-S3 Super Mini" board (22.5 x 18 mm).
//
//   MCU    : ESP32-S3FH4R2, 4 MB in-package flash, 2 MB quad PSRAM (unused).
//   USB-C  : native ESP32-S3 USB (GPIO19/20) -> Betaflight USB VCP.
//            No USB-UART bridge; UART0 (GPIO43/44) is on the TX/RX pins.
//   LED    : WS2812 RGB LED on GPIO48 (plus a red power/charge LED).
//   Keys   : BOOT (GPIO0), RESET (EN).
//   Sensors: none on board - GY-91 (MPU-9250 + BMP280) on SPI0.
//
// Pin access:
//   Edge pins : 5V, GND, 3V3, TX(43), RX(44), GPIO1-13.
//   Bottom pads: GPIO14-18, 21, 33-42, 45-48 (castellated / solder pads).
//
// Pins NOT used here on purpose:
//   GPIO0/45/46  - strapping pins (boot mode / VDD_SPI). GPIO3 is used for
//                  the BMP280 CS, see below.
//   GPIO39-42    - JTAG (MTCK/MTDO/MTDI/MTMS), kept free for on-target debug.
//   GPIO19/20    - native USB D-/D+.
//
// GPIOn == PAn in Betaflight pin tags.
// ---------------------------------------------------------------------------

#define FC_TARGET_MCU     ESP32S3

#define BOARD_NAME        ESP32S3_SUPER_MINI
#define MANUFACTURER_ID   CUST

// --- GY-91: MPU-9250 (gyro/acc) + BMP280 (baro), both on SPI0 (FSPI) -------
// GY-91 pins: VIN 3V3 GND SCL SDA SDO/SAO NCS CSB. Both chips share the bus
// and each has its own chip select. All wires go to edge pins:
//   3V3 -> 3V3 (or VIN -> 5V), GND -> GND,
//   SCL -> GPIO12 (SCK), SDA -> GPIO11 (MOSI), SDO/SAO -> GPIO13 (MISO),
//   NCS -> GPIO10 (MPU-9250 CS), CSB -> GPIO3 (BMP280 CS).
// The GY-91 has no INT pin, so the gyro is polled (no data-ready EXTI).
// GPIO3 is a strapping pin, but it only selects the JTAG source when the
// STRAP_JTAG_SEL eFuse is burned (not the case on stock chips); here it is
// an output (BMP280 CSB, idle high).
// The MPU-9250's AK8963 mag is only reachable over the MPU's aux I2C and is
// not enabled.
#define USE_ACC
#define USE_GYRO
#define USE_ACC_SPI_MPU9250
#define USE_GYRO_SPI_MPU9250
#define USE_ACC_SPI_MPU6500
#define USE_GYRO_SPI_MPU6500

#define USE_SPI_GYRO
#define GYRO_1_SPI_INSTANCE  SPI0
#define GYRO_1_CS_PIN        PA10   // edge pin 10, GY-91 NCS
#define GYRO_1_ALIGN         CW0_DEG

#define SPI0_SCK_PIN         PA12   // edge pin 12, GY-91 SCL
#define SPI0_SDI_PIN         PA13   // edge pin 13, MISO <- GY-91 SDO/SAO
#define SPI0_SDO_PIN         PA11   // edge pin 11, MOSI -> GY-91 SDA

#define USE_BARO
#define USE_BARO_SPI_BMP280
#define BARO_SPI_INSTANCE    SPI0
#define BARO_CS_PIN          PA3    // edge pin 3, GY-91 CSB

// --- I2C ------------------------------------------------------------------
// No I2C bus is defined: the baro is on SPI and the ESP32-S3 port has no
// magnetometer support (USE_MAG is undefined in its target.h), so GPIO8/9
// (the only I2C0-capable edge pins) are used for the GPS UART instead.

// --- UARTs -----------------------------------------------------------------
// UART0: receiver port (ELRS/CRSF) on the TX/RX edge pins. There is no
//        on-board USB-UART bridge; the ROM bootloader prints a few boot
//        messages here at power-up, which ELRS receivers ignore.
//        Receiver TX -> RX pin (GPIO44), receiver RX -> TX pin (GPIO43).
// UART1: spare port (bottom pads 17/18).
// UART2: GPS on edge pins 8/9 (the ESP32 GPIO matrix routes UARTs to any
//        pin). GPS TX -> GPIO9 (FC RX), GPS RX -> GPIO8 (FC TX).
#define UART0_TX_PIN         PA43   // edge pin TX -> receiver RX
#define UART0_RX_PIN         PA44   // edge pin RX <- receiver TX
#define UART1_TX_PIN         PA17   // bottom pad 17
#define UART1_RX_PIN         PA18   // bottom pad 18
#define UART2_TX_PIN         PA8    // edge pin 8 -> GPS RX
#define UART2_RX_PIN         PA9    // edge pin 9 <- GPS TX

// --- ADC -------------------------------------------------------------------
// No divider on the board: battery voltage must be fed to GPIO1 (ADC1_CH0)
// through an external divider. Scale 110 assumes 10k/1k (VBAT/11); keep the
// pin below 3.3 V and calibrate vbat_scale on the bench.
#define USE_ADC
#define ADC_VBAT_PIN         PA1    // edge pin 1
#define ADC_CURR_PIN         PA2    // edge pin 2

// --- Motors ----------------------------------------------------------------
#define MOTOR1_PIN           PA4    // edge pin 4
#define MOTOR2_PIN           PA5    // edge pin 5
#define MOTOR3_PIN           PA6    // edge pin 6
#define MOTOR4_PIN           PA7    // edge pin 7

// --- LED strip -------------------------------------------------------------
// On-board WS2812 used as a status indicator (green disarmed / blue armed,
// blinking on warnings), dimmed.
#define LED_STRIP_PIN        PA48   // on-board RGB LED
#define LED_STRIP_DEFAULT_BRIGHTNESS 20
#define LED_STRIP_DEFAULT_LED0  DEFINE_LED(0, 0, 0, 0, LED_FUNCTION_ARM_STATE, LED_FLAG_OVERLAY(LED_OVERLAY_WARNING))

// --- Beeper ----------------------------------------------------------------
// External active 5 V buzzer switched low-side by an NPN transistor: 1k from
// GPIO21 to the base, emitter to GND, buzzer between 5V and the collector.
// For a passive buzzer add BEEPER_PWM_HZ (e.g. 2700).
#define USE_BEEPER
#define BEEPER_PIN           PA21   // bottom pad 21
#define BEEPER_INVERTED

// --- Defaults --------------------------------------------------------------
#define DEFAULT_MOTOR_PROTOCOL          MOTOR_PROTOCOL_PWM
#define DEFAULT_FEATURES                (FEATURE_LED_STRIP | FEATURE_GPS)

// GPS (u-blox / M10 modules, auto-configured at 57600 baud) on UART2.
#define GPS_UART                        SERIAL_PORT_UART2

// Serial RX (CRSF / ELRS) on UART0 (TX/RX edge pins).
#define DEFAULT_RX_FEATURE              FEATURE_RX_SERIAL
#define SERIALRX_UART                   SERIAL_PORT_UART0
#define SERIALRX_PROVIDER               SERIALRX_CRSF

#define DEFAULT_VOLTAGE_METER_SOURCE    VOLTAGE_METER_ADC
#define DEFAULT_VOLTAGE_METER_SCALE     110
#define DEFAULT_CURRENT_METER_SOURCE    CURRENT_METER_ADC
#define DEFAULT_BLACKBOX_DEVICE         BLACKBOX_DEVICE_SERIAL

// The ESP32 PID/control task is ~470 us: run PID at 1 kHz (gyro 8 kHz) to keep
// the scheduler in budget.
#define DEFAULT_PID_PROCESS_DENOM       8
