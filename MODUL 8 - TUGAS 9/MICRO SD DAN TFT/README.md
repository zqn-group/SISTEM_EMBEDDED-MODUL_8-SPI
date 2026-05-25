# ESP32 SPI Micro SD + LCD TFT ST7735

Project ESP32 dengan FreeRTOS untuk mengirim data ke Micro SD card dan LCD TFT secara bersamaan.

## Hardware

- **ESP32 DevKit V1 DOIT**
- **Micro SD Module (SPI)**
- **LCD TFT ST7735 1.8" 128x160** (warna merah)

## Wiring Diagram

### Micro SD Module (SPI)

| Micro SD Pin | ESP32 Pin | Keterangan |
|--------------|-----------|------------|
| CS           | GPIO 5    | Chip Select |
| MOSI         | GPIO 23   | Master Out Slave In (shared) |
| MISO         | GPIO 19   | Master In Slave Out (shared) |
| SCK          | GPIO 18   | Serial Clock (shared) |
| VCC          | 3.3V      | Power |
| GND          | GND       | Ground |

### LCD TFT ST7735 1.8" (SPI)

| LCD Pin | ESP32 Pin | Keterangan |
|---------|-----------|------------|
| CS      | GPIO 15   | Chip Select |
| DC (A0) | GPIO 2    | Data/Command |
| MOSI (SDA) | GPIO 23 | Master Out Slave In (shared) |
| SCK     | GPIO 18   | Serial Clock (shared) |
| RST     | GPIO 4    | Reset |
| VCC     | 3.3V atau 5V | Power (sesuai module) |
| GND     | GND       | Ground |
| LED (BL)| 3.3V      | Backlight (optional) |

### Catatan Penting

- **MOSI (GPIO 23), MISO (GPIO 19), dan SCK (GPIO 18)** adalah shared SPI bus antara SD card dan LCD
- **CS (Chip Select)** berbeda untuk setiap device:
  - SD Card CS = GPIO 5
  - LCD CS = GPIO 15
- Pastikan Micro SD card sudah diformat FAT32
- LCD TFT merah biasanya support 3.3V dan 5V, cek spesifikasi module kamu

## Diagram ASCII

```
                    ESP32 DevKit V1 DOIT
                    ┌─────────────────┐
                    │                 │
    ┌───────────────┤ GPIO 23 (MOSI) ├──────────┬──────────┐
    │               │ GPIO 19 (MISO) ├──────┐   │          │
    │       ┌───────┤ GPIO 18 (SCK)  ├────┐ │   │          │
    │       │       │                 │    │ │   │          │
    │       │   ┌───┤ GPIO 5         │    │ │   │          │
    │       │   │   │ GPIO 15        ├──┐ │ │   │          │
    │       │   │   │ GPIO 2         ├┐ │ │ │   │          │
    │       │   │   │ GPIO 4         ├┼┐│ │ │   │          │
    │       │   │   │                 │││││ │   │          │
    │       │   │   │ 3.3V           ├┼┼┼┼─┼───┼──────────┼──┐
    │       │   │   │ GND            ├┼┼┼┼─┼───┼──────────┼──┼──┐
    │       │   │   └─────────────────┘│││││   │          │  │  │
    │       │   │                      │││││   │          │  │  │
    │       │   │   ┌──────────────────┘││││   │          │  │  │
    │       │   │   │  ┌────────────────┘│││   │          │  │  │
    │       │   │   │  │  ┌──────────────┘││   │          │  │  │
    │       │   │   │  │  │  ┌────────────┘│   │          │  │  │
    │       │   │   │  │  │  │             │   │          │  │  │
    │   ┌───▼───▼───▼──▼──▼──▼──┐      ┌───▼───▼──────────▼──▼──▼──┐
    │   │ Micro SD Module (SPI) │      │ LCD TFT ST7735 1.8"       │
    │   ├───────────────────────┤      ├───────────────────────────┤
    └──►│ MOSI                  │      │ MOSI (SDA)                │
    ┌──►│ MISO                  │      │ SCK                       │
    └──►│ SCK                   │      │ CS ◄──────────────────────┘
        │ CS ◄──────────────────┘      │ DC (A0) ◄─────────────────┘
        │ VCC ◄────────────────────────┤ RST ◄─────────────────────┘
        │ GND ◄────────────────────────┤ VCC ◄─────────────────────┘
        └───────────────────────────────┤ GND ◄─────────────────────┘
                                        └───────────────────────────┘
```

## FreeRTOS Task Structure

Program menggunakan 3 FreeRTOS tasks:

1. **vTaskDataGenerator** (Core 0, Priority 1)
   - Generate data "hello word" setiap 1 detik
   - Notify task SD Writer dan LCD Updater

2. **vTaskSDWriter** (Core 1, Priority 2)
   - Menerima notifikasi dari Data Generator
   - Write data ke SD card (file: `/data.txt`)
   - Print indikator ke serial monitor

3. **vTaskLCDUpdater** (Core 1, Priority 2)
   - Menerima notifikasi dari Data Generator
   - Update display LCD dengan data baru
   - Print indikator ke serial monitor

## Output Serial Monitor

```
=== ESP32 SPI Micro SD + LCD TFT ===
Initializing...

SD Card Type: SDHC
SD Card Size: 8192 MB
[OK] SD Card initialized
[OK] LCD TFT initialized

=== Starting FreeRTOS Tasks ===

All tasks created successfully!
✓ Data berhasil dikirim ke SD card: [1] hello word #1
✓ Data berhasil ditampilkan di LCD: hello word #1
✓ Data berhasil dikirim ke SD card: [2] hello word #2
✓ Data berhasil ditampilkan di LCD: hello word #2
✓ Data berhasil dikirim ke SD card: [3] hello word #3
✓ Data berhasil ditampilkan di LCD: hello word #3
...
```

## Cara Upload via PlatformIO

1. **Buka folder project di VS Code**
   ```
   File > Open Folder > pilih "tugas spi micro sd dan lcd tft"
   ```

2. **Install dependencies** (otomatis saat pertama kali build)
   - PlatformIO akan download library yang dibutuhkan

3. **Build project**
   - Klik icon PlatformIO di sidebar
   - Pilih "Build" atau tekan `Ctrl+Alt+B`

4. **Upload ke ESP32**
   - Hubungkan ESP32 ke komputer via USB
   - Klik "Upload" atau tekan `Ctrl+Alt+U`

5. **Monitor serial output**
   - Klik "Monitor" atau tekan `Ctrl+Alt+S`
   - Baud rate: 115200

## File Structure

```
tugas spi micro sd dan lcd tft/
├── platformio.ini          # PlatformIO configuration
├── src/
│   └── main.cpp           # Main program dengan FreeRTOS
└── README.md              # Dokumentasi dan wiring
```

## Troubleshooting

### SD Card tidak terdeteksi
- Pastikan SD card sudah diformat FAT32
- Cek koneksi wiring, terutama CS pin
- Coba ganti SD card dengan yang lain

### LCD tidak menyala
- Cek koneksi VCC dan GND
- Pastikan backlight (LED pin) terhubung ke 3.3V
- Coba ganti `initR(INITR_BLACKTAB)` dengan `initR(INITR_REDTAB)` di kode

### Compile error
- Pastikan PlatformIO sudah terinstall
- Pastikan board `esp32doit-devkit-v1` sudah terinstall
- Coba clean project: `pio run -t clean`

## Modifikasi

### Ubah interval pengiriman data
Edit di `vTaskDataGenerator`:
```cpp
const TickType_t xFrequency = pdMS_TO_TICKS(2000); // 2 detik
```

### Ubah text yang dikirim
Edit di `vTaskSDWriter` dan `vTaskLCDUpdater`:
```cpp
snprintf(buffer, sizeof(buffer), "Your text here #%lu", dataCounter);
```

### Ubah nama file SD card
Edit di global variables:
```cpp
const char* dataFileName = "/mydata.txt";
```

## Author

Created for ESP32 learning project - SPI communication with multiple devices using FreeRTOS.
