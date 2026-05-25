/**
 * @file config.h
 * @brief Configuration for TFT LCD SPI Display
 * 
 * Hardware: ESP32 DevKit V1 + TFT LCD Display (ST7735 or ILI9341)
 * 
 * Pin Mapping:
 *   TFT_MOSI  -> GPIO13
 *   TFT_MISO  -> GPIO12
 *   TFT_SCLK  -> GPIO14
 *   TFT_CS    -> GPIO15
 *   TFT_DC    -> GPIO2
 *   TFT_RST   -> GPIO4
 */

#ifndef CONFIG_H
#define CONFIG_H

// SPI Host selection
#define SPI_HOST_ID         SPI2_HOST       // HSPI

// SPI Pin definitions for TFT
#define PIN_NUM_MOSI        13
#define PIN_NUM_MISO        12
#define PIN_NUM_SCLK        14
#define PIN_NUM_CS          15

// TFT Control Pins
#define PIN_NUM_DC          2               // Data/Command pin
#define PIN_NUM_RST         4               // Reset pin

// SPI Configuration for TFT
#define SPI_CLOCK_SPEED     (10 * 1000 * 1000)  // 10 MHz for TFT
#define SPI_MODE            0                     // SPI Mode 0
#define SPI_MAX_TRANSFER    4096                  // Maximum transfer size in bytes

// TFT Display Configuration
#define TFT_WIDTH           240
#define TFT_HEIGHT          320
#define TFT_ROTATION        0                    // 0-3 for different orientations

// Color definitions (RGB565)
#define COLOR_BLACK         0x0000
#define COLOR_WHITE         0xFFFF
#define COLOR_RED           0xF800
#define COLOR_GREEN         0x07E0
#define COLOR_BLUE          0x001F
#define COLOR_YELLOW        0xFFE0
#define COLOR_CYAN          0x07FF
#define COLOR_MAGENTA       0xF81F

#endif // CONFIG_H
