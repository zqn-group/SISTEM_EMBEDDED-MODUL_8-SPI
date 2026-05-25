# SKEMA WIRING LCD TFT ST7735 ke ESP32

## 📋 Pin Configuration

Program menggunakan konfigurasi pin berikut:

```
#define TFT_MOSI  19    // Master Out Slave In (SDA/MOSI)
#define TFT_SCLK  18    // Serial Clock
#define TFT_CS     5    // Chip Select
#define TFT_DC     2    // Data/Command
#define TFT_RST    4    // Reset
```

---

## 🔌 Tabel Wiring LCD TFT ke ESP32

| LCD TFT Pin | Deskripsi | ESP32 GPIO | Keterangan |
|------------|-----------|-----------|-----------|
| **VCC** | Power Supply | **3.3V** | Supply 3.3V |
| **GND** | Ground | **GND** | Ground |
| **CS** | Chip Select | **GPIO 5** | Aktif LOW |
| **RESET** | Reset | **GPIO 4** | Aktif LOW |
| **DC** | Data/Command | **GPIO 2** | 0=Command, 1=Data |
| **MOSI/SDA** | Master Out Slave In | **GPIO 19** | Serial Data Input |
| **SCK** | Serial Clock | **GPIO 18** | Clock Signal |
| **LED/BL** | Backlight | **3.3V** | Backlight (Optional: bisa ke GPIO dengan PWM) |
| **NO** | Not Connected | - | Tidak digunakan |

---

## 🎯 Diagram Koneksi Visual

```
┌─────────────────────────────────────────────────────────────────┐
│                          LCD TFT ST7735                         │
│                                                                 │
│  ┌────────────────────────────────────────────────────────┐   │
│  │ [LED] [SCK] [SDA] [NO] [RESET] [CS] [GND] [VCC]      │   │
│  │   ↓     ↓      ↓     ↓    ↓      ↓    ↓    ↓         │   │
│  └────────────────────────────────────────────────────────┘   │
│        ↓      ↓      ↓     ↓      ↓    ↓    ↓
└────────────────────────────────────────────────────────────────┘
      │      │      │     │      │    │    │
      │      │      │     │      │    │    └──→ VCC (3.3V)
      │      │      │     │      │    └──────→ GND
      │      │      │     │      └───────────→ GPIO 5 (CS)
      │      │      │     └─────────────────→ GPIO 4 (RST)
      │      │      └──────────────────────→ GPIO 2 (DC)
      │      └─────────────────────────────→ GPIO 19 (MOSI/SDA)
      └──────────────────────────────────→ GPIO 18 (SCK)
              └─── 3.3V (Backlight)


            ┌─────────────────────┐
            │       ESP32         │
            │                     │
            │  GPIO18 (SCK) ───────── SCK
            │  GPIO19 (MOSI/SDA) ── SDA
            │  GPIO2 (DC) ───────── DC
            │  GPIO5 (CS) ───────── CS
            │  GPIO4 (RST) ─────── RESET
            │  3.3V ────────────── VCC
            │  GND ─────────────── GND
            │                     │
            └─────────────────────┘
```

---

## 📝 Langkah-Langkah Pemasangan

1. **Siapkan Kabel Jumper** (Female-to-Female atau sesuai kebutuhan)

2. **Hubungkan Pin VCC dan GND:**
   - LCD VCC → ESP32 3.3V
   - LCD GND → ESP32 GND

3. **Hubungkan Pin SPI:**
   - LCD SCK → ESP32 GPIO 18
   - LCD SDA (MOSI) → ESP32 GPIO 19

4. **Hubungkan Pin Control:**
   - LCD CS → ESP32 GPIO 5
   - LCD DC → ESP32 GPIO 2
   - LCD RESET → ESP32 GPIO 4

5. **Hubungkan Backlight:**
   - LCD LED → ESP32 3.3V (atau GPIO untuk kontrol PWM)

6. **Verifikasi Koneksi:**
   - Periksa semua kabel sudah terhubung dengan benar
   - Tidak ada koneksi yang longgar
   - Tegangan supply stabil

---

## ⚡ Pin Summary untuk Referensi Cepat

| Fungsi | LCD Pin | ESP32 Pin |
|--------|---------|-----------|
| Power | VCC | 3.3V |
| Ground | GND | GND |
| Clock | SCK | 18 |
| Data | SDA/MOSI | 19 |
| Select | CS | 5 |
| Data/Command | DC | 2 |
| Reset | RST | 4 |
| Backlight | LED | 3.3V |

---

## 🔍 Troubleshooting Tips

- **Layar tidak menyala?**
  - Periksa koneksi VCC dan GND
  - Pastikan backlight LED terhubung
  - Cek resistor pull-up pada line DC dan CS jika diperlukan

- **Tampilan garbled/korup?**
  - Periksa koneksi SCK dan MOSI
  - Verifikasi GPIO pins sesuai dengan #define di program
  - Periksa kecepatan SPI (baurate)

- **Program upload berhasil tapi tidak ada output?**
  - Verifikasi pin RESET terhubung dengan benar
  - Periksa konfigurasi #define pin di program

---

## 📌 Catatan Penting

✅ Program sudah dikonfigurasi dengan pin ini  
✅ Jangan ubah #define pin jika sudah terkoneksi  
✅ Gunakan kabel jumper berkualitas  
✅ Pastikan semua koneksi kuat dan tidak longgar  
✅ Tegangan supply stabil di 3.3V untuk ESP32

