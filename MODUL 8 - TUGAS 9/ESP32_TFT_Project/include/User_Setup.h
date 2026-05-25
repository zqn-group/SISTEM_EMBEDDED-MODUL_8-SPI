// ============================================
// USER_SETUP.h - Configuration for TFT_eSPI
// ST7735 Display with ESP32
// ============================================

// Display model - ST7735
#define ST7735_DRIVER
#define TFT_WIDTH  160
#define TFT_HEIGHT 160

// ============================================
// SPI Pin Configuration for ESP32
// ============================================
#define TFT_MOSI 19  // D19 (GPIO19) - SPI MOSI (Master Out Slave In) / SDA / SDI
#define TFT_MISO -1  // Not used (dapat dihapus atau set -1)
#define TFT_SCLK 18  // D18 (GPIO18) - SPI Clock / SCK
#define TFT_CS   5   // D5 (GPIO5)   - Chip Select / CS
#define TFT_DC   2   // D2 (GPIO2)   - Data/Command / AO / RS
#define TFT_RST  4   // D4 (GPIO4)   - Reset / RST

// ============================================
// Optional: Backlight Control
// ============================================
#define TFT_BL   21  // GPIO21 - Backlight (PWM capable pin)
// #define TFT_BACKLIGHT_ON HIGH  // Set HIGH or LOW depending on your wiring

// ============================================
// SPI Speed Settings
// ============================================
#define SPI_FREQUENCY  2000000
#define SPI_READ_FREQUENCY 2000000
#define SPI_TOUCH_FREQUENCY 2000000
#define TFT_SPI_MODE 0

// ============================================
// Display Rotation
// ============================================
#define TFT_ROTATION 1  // 0=Portrait, 1=Landscape, 2=Portrait Reverse, 3=Landscape Reverse

// ============================================
// Color Definitions
// ============================================
#define TFT_BLACK       0x0000
#define TFT_WHITE       0xFFFF
#define TFT_RED         0xF800
#define TFT_GREEN       0x07E0
#define TFT_BLUE        0x001F
#define TFT_YELLOW      0xFFE0
#define TFT_CYAN        0x07FF
#define TFT_MAGENTA     0xF81F

// ============================================
// Additional Settings
// ============================================
#define LOAD_GLCD      // Font 1. Original Adafruit 8 pixel font needs ~1820 bytes in FLASH
#define LOAD_FONT2     // Font 2. Small 16 pixel high font
#define LOAD_FONT4     // Font 4. Medium 26 pixel high font
#define LOAD_FONT6     // Font 6. Large 48 pixel high font
#define LOAD_FONT7     // Font 7. 7-segment 48 pixel high font
#define LOAD_FONT8     // Font 8. Large 75 pixel high font (only 1234567890 and colon)

#define SMOOTH_FONT

// ============================================
// Library Optimizations
// ============================================
#define USE_HSPI_PORT   // Use HSPI port for SPI (default is VSPI on ESP32)
