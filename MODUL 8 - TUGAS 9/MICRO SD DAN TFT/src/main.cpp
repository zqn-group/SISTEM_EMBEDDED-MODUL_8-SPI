/*
  ESP32 DevKit V1 DOIT - SPI Micro SD + LCD TFT ST7735

  Hardware:
  - ESP32 DevKit V1 DOIT
  - Micro SD Module (SPI)
  - LCD TFT ST7735 1.8" 128x160 (merah)

  Features:
  - FreeRTOS tasks untuk SD card writer dan LCD updater
  - Serial monitor indikator untuk setiap operasi berhasil
  - Data "hello word" dikirim setiap 1 detik
*/

#include <Arduino.h>
#include <SPI.h>
#include <SD.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ST7735.h>

// ── Pin Definitions ──────────────────────────────────────────
// Micro SD Module (SPI)
#define SD_CS    5

// LCD TFT ST7735 (SPI)
#define TFT_CS   15
#define TFT_DC   2
#define TFT_RST  4

// Shared SPI pins (ESP32 default VSPI)
// MOSI = GPIO 23
// MISO = GPIO 19
// SCK  = GPIO 18

// ── Global Objects ───────────────────────────────────────────
Adafruit_ST7735 tft = Adafruit_ST7735(TFT_CS, TFT_DC, TFT_RST);

// ── Global Variables ─────────────────────────────────────────
bool sdReady = false;
bool tftReady = false;
uint32_t dataCounter = 0;
const char* dataFileName = "/data.txt";

// FreeRTOS handles
TaskHandle_t taskSDHandle = NULL;
TaskHandle_t taskLCDHandle = NULL;
SemaphoreHandle_t dataSemaphore = NULL;

// ── Function Prototypes ──────────────────────────────────────
void vTaskDataGenerator(void *pvParameters);
void vTaskSDWriter(void *pvParameters);
void vTaskLCDUpdater(void *pvParameters);
bool initSDCard();
bool initTFT();
void writeToSD(const char* data);
void updateLCD(const char* data);

// ─────────────────────────────────────────────────────────────
void setup() {
  Serial.begin(115200);
  delay(1000);

  Serial.println("\n=== ESP32 SPI Micro SD + LCD TFT ===");
  Serial.println("Initializing...\n");

  // Initialize SPI
  SPI.begin();

  // Initialize SD Card
  sdReady = initSDCard();
  if (sdReady) {
    Serial.println("[OK] SD Card initialized");
  } else {
    Serial.println("[ERROR] SD Card initialization failed!");
  }

  // Initialize LCD TFT
  tftReady = initTFT();
  if (tftReady) {
    Serial.println("[OK] LCD TFT initialized");
  } else {
    Serial.println("[ERROR] LCD TFT initialization failed!");
  }

  Serial.println("\n=== Starting FreeRTOS Tasks ===\n");

  // Create semaphore
  dataSemaphore = xSemaphoreCreateBinary();

  // Create FreeRTOS tasks
  xTaskCreatePinnedToCore(
    vTaskDataGenerator,   // Task function
    "DataGenerator",      // Task name
    4096,                 // Stack size
    NULL,                 // Parameters
    1,                    // Priority
    NULL,                 // Task handle
    0                     // Core 0
  );

  xTaskCreatePinnedToCore(
    vTaskSDWriter,
    "SDWriter",
    4096,
    NULL,
    2,
    &taskSDHandle,
    1                     // Core 1
  );

  xTaskCreatePinnedToCore(
    vTaskLCDUpdater,
    "LCDUpdater",
    4096,
    NULL,
    2,
    &taskLCDHandle,
    1                     // Core 1
  );

  Serial.println("All tasks created successfully!");
}

// ─────────────────────────────────────────────────────────────
void loop() {
  // Empty - semua dihandle oleh FreeRTOS tasks
  vTaskDelay(portMAX_DELAY);
}

// ── FreeRTOS Task: Data Generator ────────────────────────────
void vTaskDataGenerator(void *pvParameters) {
  TickType_t xLastWakeTime = xTaskGetTickCount();
  const TickType_t xFrequency = pdMS_TO_TICKS(1000); // 1 detik

  while (1) {
    dataCounter++;

    // Notify SD writer task
    if (taskSDHandle != NULL) {
      xTaskNotifyGive(taskSDHandle);
    }

    // Notify LCD updater task
    if (taskLCDHandle != NULL) {
      xTaskNotifyGive(taskLCDHandle);
    }

    // Wait for next cycle (1 detik)
    vTaskDelayUntil(&xLastWakeTime, xFrequency);
  }
}

// ── FreeRTOS Task: SD Card Writer ────────────────────────────
void vTaskSDWriter(void *pvParameters) {
  while (1) {
    // Wait for notification from data generator
    ulTaskNotifyTake(pdTRUE, portMAX_DELAY);

    if (sdReady) {
      // Prepare data dengan timestamp
      char buffer[64];
      unsigned long timestamp = millis() / 1000;
      snprintf(buffer, sizeof(buffer), "[%lu] hello word #%lu", timestamp, dataCounter);

      // Write to SD card
      writeToSD(buffer);

      // Print indikator ke serial monitor
      Serial.printf("✓ Data berhasil dikirim ke SD card: %s\n", buffer);
    } else {
      Serial.println("✗ SD card Menerima Data!");
    }
  }
}

// ── FreeRTOS Task: LCD Updater ───────────────────────────────
void vTaskLCDUpdater(void *pvParameters) {
  while (1) {
    // Wait for notification from data generator
    ulTaskNotifyTake(pdTRUE, portMAX_DELAY);

    if (tftReady) {
      // Prepare data
      char buffer[32];
      snprintf(buffer, sizeof(buffer), "hello word #%lu", dataCounter);

      // Update LCD
      updateLCD(buffer);

      // Print indikator ke serial monitor
      Serial.printf("✓ Data berhasil ditampilkan di LCD: %s\n", buffer);
    } else {
      Serial.println("✗ LCD tidak siap!");
    }
  }
}

// ── Initialize SD Card ───────────────────────────────────────
bool initSDCard() {
  if (!SD.begin(SD_CS)) {
    return false;
  }

  uint8_t cardType = SD.cardType();
  if (cardType == CARD_NONE) {
    return false;
  }

  // Print SD card info
  Serial.print("SD Card Type: ");
  if (cardType == CARD_MMC) {
    Serial.println("MMC");
  } else if (cardType == CARD_SD) {
    Serial.println("SDSC");
  } else if (cardType == CARD_SDHC) {
    Serial.println("SDHC");
  } else {
    Serial.println("UNKNOWN");
  }

  uint64_t cardSize = SD.cardSize() / (1024 * 1024);
  Serial.printf("SD Card Size: %llu MB\n", cardSize);

  return true;
}

// ── Initialize LCD TFT ───────────────────────────────────────
bool initTFT() {
  // Initialize ST7735 1.8" 128x160
  // Use initR(INITR_BLACKTAB) for most red tab displays
  tft.initR(INITR_BLACKTAB);

  // Rotate display (0, 1, 2, or 3)
  tft.setRotation(1); // Landscape mode

  // Clear screen
  tft.fillScreen(ST77XX_BLACK);

  // Display welcome message
  tft.setTextColor(ST77XX_WHITE);
  tft.setTextSize(1);
  tft.setCursor(10, 10);
  tft.println("ESP32 Ready!");
  tft.setCursor(10, 25);
  tft.println("Waiting data...");

  return true;
}

// ── Write to SD Card ─────────────────────────────────────────
void writeToSD(const char* data) {
  File file = SD.open(dataFileName, FILE_APPEND);
  if (!file) {
    Serial.println("Failed to open file for writing");
    return;
  }

  file.println(data);
  file.close();
}

// ── Update LCD Display ───────────────────────────────────────
void updateLCD(const char* data) {
  // Clear previous text area
  tft.fillRect(0, 50, 160, 30, ST77XX_BLACK);

  // Display new data
  tft.setTextColor(ST77XX_GREEN);
  tft.setTextSize(2);
  tft.setCursor(10, 55);
  tft.println(data);

  // Display counter
  tft.setTextColor(ST77XX_YELLOW);
  tft.setTextSize(1);
  tft.setCursor(10, 90);
  tft.printf("Count: %lu", dataCounter);
}
