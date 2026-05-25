#ifndef CONFIG_H
#define CONFIG_H

// SD Card Pin Definitions (SPI mode, VSPI default ESP32)
#define SD_MOSI_PIN     23
#define SD_MISO_PIN     19
#define SD_SCLK_PIN     18
#define SD_CS_PIN       5

// SPI Configuration
#define SD_SPI_HOST     SPI2_HOST
#define SD_SPI_CLOCK    1000000   // 1 MHz for maximum SD card init compatibility

// File paths
#define MOUNT_POINT     "/sdcard"
#define TEST_FILE       MOUNT_POINT"/test.txt"
#define DATA_FILE       MOUNT_POINT"/data.csv"

// Buffer sizes
#define READ_BUFFER_SIZE    512
#define WRITE_BUFFER_SIZE   512

#endif // CONFIG_H
