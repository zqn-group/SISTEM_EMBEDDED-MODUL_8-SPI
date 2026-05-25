// ============================================
// USER_SETUP.h - Configuration for TFT_eSPI
// ST7735 Display with ESP32 (Working Config)
// ============================================

#define ST7735_DRIVER
#define TFT_WIDTH  160
#define TFT_HEIGHT 160

// ============================================
// SPI Pin Configuration for ESP32
// ============================================
#define TFT_MOSI 19
#define TFT_MISO -1
#define TFT_SCLK 18
#define TFT_CS   5
#define TFT_DC   2
#define TFT_RST  4

// ============================================
// SPI Settings
// ============================================
#define SPI_FREQUENCY  2000000
#define TFT_SPI_MODE 0

// ============================================
// Display Rotation
// ============================================
#define TFT_ROTATION 1

// ============================================
// Font Options
// ============================================
#define LOAD_GLCD
#define LOAD_FONT2
#define LOAD_FONT4
#define LOAD_FONT6
#define LOAD_FONT7
#define LOAD_FONT8

#define SMOOTH_FONT
