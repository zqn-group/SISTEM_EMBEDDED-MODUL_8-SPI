#include <Adafruit_GFX.h>
#include <Adafruit_ST7735.h>
#include <SPI.h>
#include <math.h>

// Definisi pin disesuaikan dengan wiring kamu sebelumnya
#define TFT_MOSI 19
#define TFT_SCLK 18
#define TFT_CS    5
#define TFT_DC    2
#define TFT_RST   4

// Inisialisasi LCD ST7735 dengan pin custom
Adafruit_ST7735 tft = Adafruit_ST7735(TFT_CS, TFT_DC, TFT_MOSI, TFT_SCLK, TFT_RST);

// Warna custom untuk tema luar angkasa
#define SPACE_BLACK   0x0000  // Hitam pekat
#define SPACE_BLUE    0x0019  // Biru gelap
#define SPACE_BLUE_LIGHT 0x005F  // Biru lebih terang
#define SPACE_WHITE   0xFFFF  // Putih glossy
#define NEBULA_PURPLE 0x8017  // Ungu nebula

// Warna custom untuk tema romance
#define ROMANCE_DARK  0x0800  // Merah gelap
#define ROMANCE_RED   0xF800  // Merah cerah
#define ROMANCE_PINK  0xF81F  // Pink
#define ROMANCE_WHITE 0xFFFF  // Putih
#define ROMANCE_GOLD  0xFEA0  // Gold

// Warna custom untuk tema pets
#define PETS_BG       0x0200  // Hijau gelap (grass)
#define PETS_YELLOW   0xFFE0  // Kuning (bintang, mata)
#define PETS_BLACK    0x0000  // Hitam (detail)
#define PETS_WHITE    0xFFFF  // Putih
#define PETS_ORANGE   0xFE40  // Orange (kucing/burung)
#define PETS_PINK_PET 0xF81F  // Pink (pig)

// Variabel untuk animasi
int starOffset = 0;
unsigned long lastUpdateTime = 0;
int themeCounter = 0;  // 0=Space, 1=Romance, 2=Pets
unsigned long themeStartTime = 0;
int lastActiveTheme = -1;  // Track tema sebelumnya untuk detect perubahan

void setup() {
    Serial.begin(115200);
    delay(2000);
    Serial.println("\n\n====== ESP32 ST7735 - Modul 08 SPI (3 THEME ROTATION) ======");

    // Inisialisasi layar (Gunakan INITR_BLACKTAB atau INITR_GREENTAB tergantung varian ST7735 kamu)
    tft.initR(INITR_BLACKTAB); 
    
    // Putar layar jika diperlukan (0-3)
    tft.setRotation(1); 
    
    // Fill layar awal dengan warna hitam
    tft.fillScreen(SPACE_BLACK);
    
    Serial.println("3 Theme Rotation Display Ready!");
    themeStartTime = millis();
    lastActiveTheme = 0;
    delay(500);
}

void drawStars(int offset) {
    // Draw random stars dengan pattern yang bergerak
    srand(12345); // Seed yang sama untuk pattern konsisten
    for(int i = 0; i < 40; i++) {
        int x = (rand() % 160 + offset) % 160;
        int y = rand() % 128;
        int size = (rand() % 2) + 1;
        tft.fillCircle(x, y, size, SPACE_WHITE);
    }
}

void drawPlanet(int x, int y, int radius, uint16_t color) {
    // Draw planet dengan border glossy
    tft.fillCircle(x, y, radius, color);
    tft.drawCircle(x, y, radius, SPACE_WHITE);
    // Highlight untuk efek glossy
    tft.fillCircle(x - radius/3, y - radius/3, radius/4, SPACE_WHITE);
}

void drawSpaceTheme() {
    // Background luar angkasa hitam pekat
    tft.fillScreen(SPACE_BLACK);
    
    // Draw stars di background
    drawStars(starOffset);
    
    // Draw decorative line di atas
    tft.drawLine(0, 15, 160, 15, SPACE_BLUE_LIGHT);
    tft.drawLine(0, 16, 160, 16, SPACE_BLUE);
    
    // Draw decorative planet di pojok kanan atas
    drawPlanet(145, 25, 8, SPACE_BLUE_LIGHT);
    
    // Draw nebula effect dengan garis-garis
    tft.drawLine(140, 40, 160, 50, NEBULA_PURPLE);
    tft.drawLine(145, 42, 160, 45, NEBULA_PURPLE);
}

void drawRandomAsteroid(int x, int y, int size) {
    // Asteroid berbentuk random
    tft.drawRect(x, y, size, size, SPACE_BLUE_LIGHT);
    tft.drawLine(x, y, x + size, y + size, SPACE_WHITE);
    tft.drawLine(x + size, y, x, y + size, SPACE_WHITE);
}

void drawComet(int x, int y, int length) {
    // Komet dengan tail
    tft.fillCircle(x, y, 3, SPACE_WHITE);
    for(int i = 0; i < length; i++) {
        int brightness = 255 - (i * 15);
        tft.drawPixel(x - i, y + (i/2), SPACE_BLUE_LIGHT);
    }
}

void drawSpaceRing(int x, int y, int radius) {
    // Ring planet
    tft.drawCircle(x, y, radius, SPACE_BLUE_LIGHT);
    tft.drawCircle(x, y, radius - 1, SPACE_BLUE_LIGHT);
}

void drawRandomSpaceShapes() {
    // Gambar bentuk-bentuk random luar angkasa
    srand(millis() / 5000); // Seed yang berubah setiap 5 detik
    
    // Draw random asteroids
    for(int i = 0; i < 3; i++) {
        int x = (rand() % 130) + 5;
        int y = (rand() % 100) + 20;
        int size = (rand() % 15) + 5;
        drawRandomAsteroid(x, y, size);
    }
    
    // Draw random comets
    for(int i = 0; i < 2; i++) {
        int x = (rand() % 140) + 10;
        int y = (rand() % 80) + 25;
        int length = (rand() % 15) + 8;
        drawComet(x, y, length);
    }
    
    // Draw random planets dengan ring
    for(int i = 0; i < 2; i++) {
        int x = (rand() % 120) + 20;
        int y = (rand() % 80) + 30;
        int radius = (rand() % 12) + 5;
        
        uint16_t colors[] = {SPACE_BLUE, SPACE_BLUE_LIGHT, NEBULA_PURPLE};
        uint16_t planetColor = colors[rand() % 3];
        
        drawPlanet(x, y, radius, planetColor);
        
        // Add ring ke beberapa planet
        if(rand() % 2) {
            drawSpaceRing(x, y, radius + 4);
        }
    }
    
    // Draw random star clusters
    for(int i = 0; i < 15; i++) {
        int x = rand() % 160;
        int y = rand() % 128;
        int clusterSize = (rand() % 3) + 1;
        
        for(int j = 0; j < clusterSize; j++) {
            int offsetX = (rand() % 5) - 2;
            int offsetY = (rand() % 5) - 2;
            tft.fillCircle(x + offsetX, y + offsetY, 1, SPACE_WHITE);
        }
    }
    
    // Draw some geometric patterns
    for(int i = 0; i < 3; i++) {
        int x = rand() % 150;
        int y = rand() % 100 + 20;
        int size = (rand() % 10) + 3;
        
        // Alternating rectangles and diamonds
        if(rand() % 2) {
            tft.drawRect(x, y, size, size, SPACE_BLUE_LIGHT);
        } else {
            // Diamond shape
            int px = x + size/2;
            int py = y + size/2;
            tft.drawLine(px, py - size/2, px + size/2, py, SPACE_BLUE_LIGHT);
            tft.drawLine(px + size/2, py, px, py + size/2, SPACE_BLUE_LIGHT);
            tft.drawLine(px, py + size/2, px - size/2, py, SPACE_BLUE_LIGHT);
            tft.drawLine(px - size/2, py, px, py - size/2, SPACE_BLUE_LIGHT);
        }
    }
}

// ===== TEMA ROMANCE =====
void drawPerfectHeart(int cx, int cy, int size, uint16_t color) {
    // Draw a perfect heart shape using filled rectangles and circles
    
    // Top left bump
    for(int y = -size; y < 0; y++) {
        for(int x = -size; x < -size/2; x++) {
            int dist = (x + size/2)*(x + size/2) + (y + size/2)*(y + size/2);
            if(dist <= size*size/4) {
                tft.drawPixel(cx + x, cy + y, color);
            }
        }
    }
    
    // Top right bump
    for(int y = -size; y < 0; y++) {
        for(int x = size/2; x < size; x++) {
            int dist = (x - size/2)*(x - size/2) + (y + size/2)*(y + size/2);
            if(dist <= size*size/4) {
                tft.drawPixel(cx + x, cy + y, color);
            }
        }
    }
    
    // Middle to bottom point
    for(int y = 0; y <= size; y++) {
        int width = size - (y * size / (size + 2));
        for(int x = -width/2; x <= width/2; x++) {
            tft.drawPixel(cx + x, cy + y, color);
        }
    }
}

void drawLargeHeart(int cx, int cy, int size, uint16_t color) {
    // Larger and more detailed heart
    int half = size / 2;
    
    // Left bulge (top left)
    for(int y = -size; y <= -half; y++) {
        for(int x = -size; x <= 0; x++) {
            int dx = x + half;
            int dy = y + half;
            if(dx*dx + dy*dy <= half*half && x <= -size/4) {
                tft.drawPixel(cx + x, cy + y, color);
            }
        }
    }
    
    // Right bulge (top right)
    for(int y = -size; y <= -half; y++) {
        for(int x = 0; x <= size; x++) {
            int dx = x - half;
            int dy = y + half;
            if(dx*dx + dy*dy <= half*half && x >= size/4) {
                tft.drawPixel(cx + x, cy + y, color);
            }
        }
    }
    
    // Main body to bottom point
    for(int y = -half; y <= size; y++) {
        // Calculate width based on position
        int currentWidth = size - (abs(y + half) * size * 2 / (size * 3));
        if(currentWidth < 1) currentWidth = 1;
        
        for(int x = -currentWidth/2; x <= currentWidth/2; x++) {
            tft.drawPixel(cx + x, cy + y, color);
        }
    }
}

void drawRomanceTheme() {
    // Background romantis dengan warna gelap
    tft.fillScreen(ROMANCE_DARK);
    
    // Draw large beautiful hearts
    drawLargeHeart(30, 45, 14, ROMANCE_RED);
    drawLargeHeart(135, 55, 13, ROMANCE_PINK);
    drawLargeHeart(80, 80, 10, ROMANCE_RED);
    drawLargeHeart(25, 100, 8, ROMANCE_PINK);
    drawLargeHeart(140, 20, 10, ROMANCE_RED);
    drawLargeHeart(50, 25, 7, ROMANCE_PINK);
    
    // Center big heart sebagai fokus utama
    drawLargeHeart(80, 64, 18, ROMANCE_WHITE);
    
    // Decorative sparkles around main heart
    for(int i = 0; i < 12; i++) {
        float angle = (i * 3.14159 * 2) / 12;
        int sparkX = 80 + (int)(25 * cosf(angle));
        int sparkY = 64 + (int)(25 * sinf(angle));
        
        tft.fillCircle(sparkX, sparkY, 2, ROMANCE_GOLD);
        tft.drawPixel(sparkX, sparkY - 3, ROMANCE_WHITE);
        tft.drawPixel(sparkX, sparkY + 3, ROMANCE_WHITE);
        tft.drawPixel(sparkX - 3, sparkY, ROMANCE_WHITE);
        tft.drawPixel(sparkX + 3, sparkY, ROMANCE_WHITE);
    }
    
    // Top decoration line
    tft.drawLine(5, 15, 155, 15, ROMANCE_PINK);
    for(int i = 5; i <= 155; i += 8) {
        tft.fillCircle(i, 15, 1, ROMANCE_GOLD);
    }
    
    // Bottom decoration line
    tft.drawLine(5, 120, 155, 120, ROMANCE_PINK);
    for(int i = 5; i <= 155; i += 8) {
        tft.fillCircle(i, 120, 1, ROMANCE_GOLD);
    }
    
    // Vertical decorations on sides
    tft.drawLine(10, 25, 10, 110, ROMANCE_PINK);
    tft.drawLine(150, 25, 150, 110, ROMANCE_PINK);
}

// ===== TEMA PETS/ANIMALS =====
void drawSimpleCat(int x, int y, uint16_t bodyColor) {
    // Cat head
    tft.fillCircle(x, y - 5, 6, bodyColor);
    // Cat ears
    tft.fillTriangle(x - 4, y - 10, x - 3, y - 15, x - 1, y - 11, bodyColor);
    tft.fillTriangle(x + 4, y - 10, x + 3, y - 15, x + 1, y - 11, bodyColor);
    // Eyes
    tft.fillCircle(x - 2, y - 6, 1, PETS_YELLOW);
    tft.fillCircle(x + 2, y - 6, 1, PETS_YELLOW);
    // Pupils
    tft.fillCircle(x - 2, y - 6, 0, PETS_BLACK);
    tft.fillCircle(x + 2, y - 6, 0, PETS_BLACK);
    // Mouth
    tft.drawLine(x, y - 2, x - 1, y, bodyColor);
    tft.drawLine(x, y - 2, x + 1, y, bodyColor);
    // Body
    tft.fillCircle(x, y + 5, 5, bodyColor);
    // Tail
    tft.drawLine(x + 5, y + 3, x + 12, y - 2, bodyColor);
}

void drawSimpleDog(int x, int y, uint16_t bodyColor) {
    // Dog body
    tft.fillCircle(x, y + 2, 7, bodyColor);
    // Dog head
    tft.fillCircle(x - 8, y - 3, 5, bodyColor);
    // Ears
    tft.fillCircle(x - 10, y - 8, 2, bodyColor);
    tft.fillCircle(x - 6, y - 8, 2, bodyColor);
    // Eyes
    tft.fillCircle(x - 9, y - 4, 1, PETS_YELLOW);
    tft.fillCircle(x - 7, y - 4, 1, PETS_YELLOW);
    // Nose
    tft.fillCircle(x - 8, y - 1, 1, PETS_BLACK);
    // Legs
    for(int i = -3; i <= 3; i += 2) {
        tft.drawLine(x + i, y + 8, x + i, y + 13, bodyColor);
    }
    // Tail
    tft.drawLine(x + 7, y, x + 12, y - 3, bodyColor);
}

void drawSimpleBird(int x, int y, uint16_t bodyColor) {
    // Bird body
    tft.fillCircle(x, y, 4, bodyColor);
    // Bird head
    tft.fillCircle(x - 3, y - 2, 3, bodyColor);
    // Eye
    tft.fillCircle(x - 4, y - 3, 1, PETS_YELLOW);
    // Beak
    tft.drawLine(x - 6, y - 2, x - 8, y - 2, PETS_ORANGE);
    // Wings
    tft.drawLine(x, y - 2, x + 5, y - 1, bodyColor);
    tft.drawLine(x, y + 2, x + 5, y + 1, bodyColor);
    // Tail
    tft.drawLine(x - 1, y, x - 6, y + 2, bodyColor);
    // Legs
    tft.drawLine(x - 1, y + 4, x - 1, y + 6, PETS_ORANGE);
    tft.drawLine(x + 1, y + 4, x + 1, y + 6, PETS_ORANGE);
}

void drawSimpleRabbit(int x, int y, uint16_t bodyColor) {
    // Rabbit body
    tft.fillCircle(x, y + 3, 6, bodyColor);
    // Rabbit head
    tft.fillCircle(x, y - 3, 5, bodyColor);
    // Long ears
    tft.drawLine(x - 2, y - 8, x - 2, y - 15, bodyColor);
    tft.drawLine(x - 1, y - 8, x - 1, y - 15, bodyColor);
    tft.drawLine(x + 2, y - 8, x + 2, y - 15, bodyColor);
    tft.drawLine(x + 1, y - 8, x + 1, y - 15, bodyColor);
    // Eyes
    tft.fillCircle(x - 1, y - 4, 1, PETS_YELLOW);
    tft.fillCircle(x + 1, y - 4, 1, PETS_YELLOW);
    // Nose
    tft.fillCircle(x, y - 1, 1, PETS_PINK_PET);
    // Front paws
    tft.drawLine(x - 3, y + 9, x - 3, y + 12, bodyColor);
    tft.drawLine(x + 3, y + 9, x + 3, y + 12, bodyColor);
}

void drawPetsTheme() {
    // Background rumput hijau
    tft.fillScreen(PETS_BG);
    
    // Sky area
    tft.fillRect(0, 0, 160, 30, 0x049F);  // Light blue sky
    
    // Sun
    tft.fillCircle(145, 15, 8, PETS_YELLOW);
    tft.drawCircle(145, 15, 8, PETS_ORANGE);
    
    // Cloud
    tft.fillCircle(20, 10, 6, PETS_WHITE);
    tft.fillCircle(28, 10, 6, PETS_WHITE);
    tft.fillCircle(24, 6, 4, PETS_WHITE);
    
    // Random animals scattered
    srand(millis() / 5000);
    
    // Draw cats
    drawSimpleCat(30, 50, PETS_ORANGE);
    drawSimpleCat(130, 60, 0xFE00);  // Green cat
    
    // Draw dogs
    drawSimpleDog(70, 70, 0xA145);  // Brown dog
    drawSimpleDog(100, 45, 0xFFFF);  // White dog
    
    // Draw birds
    drawSimpleBird(50, 35, 0xFFE0);  // Yellow bird
    drawSimpleBird(110, 80, 0xF800);  // Red bird
    
    // Draw rabbit
    drawSimpleRabbit(75, 50, 0xFFFF);  // White rabbit
    
    // Stars
    for(int i = 0; i < 8; i++) {
        int x = (rand() % 140) + 10;
        int y = (rand() % 20) + 5;
        tft.fillCircle(x, y, 1, PETS_YELLOW);
    }
    
    // Grass tufts
    for(int i = 0; i < 160; i += 20) {
        tft.drawLine(i, 128, i + 5, 125, 0x0400);
        tft.drawLine(i + 2, 128, i + 7, 125, 0x0400);
    }
}

void loop() {
    unsigned long currentTime = millis();
    unsigned long elapsedTime = currentTime - themeStartTime;
    int activeTheme = (elapsedTime / 5000) % 3;  // Cycling every 5 seconds (0, 1, 2, 0, 1, 2, ...)
    
    // Deteksi perubahan tema
    if(activeTheme != lastActiveTheme) {
        // TRANSISI KE TEMA BARU - Flash 2 kali
        tft.fillScreen(ST77XX_BLACK);
        delay(150);
        tft.fillScreen(SPACE_BLACK);
        delay(150);
        
        // Update tema sekarang
        lastActiveTheme = activeTheme;
        
        // Display appropriate theme
        if(activeTheme == 0) {
            // ===== SPACE THEME (5 detik pertama) =====
            Serial.println("\n\n==========================================");
            Serial.println(">>> SWITCHING TO THEME 1: SPACE THEME <<<");
            Serial.println("Displaying for 5 seconds...");
            Serial.println("==========================================");
            
            drawSpaceTheme();
            drawRandomSpaceShapes();
            
        } else if(activeTheme == 1) {
            // ===== ROMANCE THEME (5 detik kedua) =====
            Serial.println("\n\n==========================================");
            Serial.println(">>> SWITCHING TO THEME 2: ROMANCE THEME <<<");
            Serial.println("Displaying for 5 seconds...");
            Serial.println("==========================================");
            
            drawRomanceTheme();
            
        } else if(activeTheme == 2) {
            // ===== PETS THEME (5 detik ketiga) =====
            Serial.println("\n\n==========================================");
            Serial.println(">>> SWITCHING TO THEME 3: PETS THEME <<<");
            Serial.println("Displaying for 5 seconds...");
            Serial.println("==========================================");
            
            drawPetsTheme();
        }
        
        Serial.print("Current Theme: ");
        Serial.println(activeTheme + 1);
        Serial.println("==========================================\n");
    }
    
    // Beri tahu progres setiap detik
    if(currentTime - lastUpdateTime > 1000) {
        lastUpdateTime = currentTime;
        
        int timeLeft = 5 - ((elapsedTime % 5000) / 1000);
        Serial.print("Time left in theme: ");
        Serial.print(timeLeft);
        Serial.println(" seconds");
    }
    
    delay(50); // Small delay untuk smooth operation
}