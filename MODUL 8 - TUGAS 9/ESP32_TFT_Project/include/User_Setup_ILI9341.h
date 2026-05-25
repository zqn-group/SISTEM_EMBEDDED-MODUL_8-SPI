// ============================================
// USER_SETUP.h - Configuration for TFT_eSPI
// ILI9341 Display with ESP32 (Alternative)
// ============================================

// Display model - ILI9341
#define ILI9341_DRIVER
#define TFT_WIDTH  320
#define TFT_HEIGHT 240

// ============================================
// SPI Pin Configuration for ESP32
// ============================================
#define TFT_MOSI 19  // D19 (GPIO19) - SPI MOSI / SDA / SDI
#define TFT_MISO -1  // Not used
#define TFT_SCLK 18  // D18 (GPIO18) - SPI Clock / SCK
#define TFT_CS   5   // D5 (GPIO5)   - Chip Select / CS
#define TFT_DC   2   // D2 (GPIO2)   - Data/Command / AO / RS
#define TFT_RST  4   // D4 (GPIO4)   - Reset / RST

// ============================================
// SPI Speed Settings
// ============================================
#define SPI_FREQUENCY  8000000  // 8 MHz

// ============================================
// Additional Settings
// ============================================
#define LOAD_GLFC
#define LOAD_FONT2
#define LOAD_FONT4
#define LOAD_FONT6
#define LOAD_FONT7
#define LOAD_FONT8
