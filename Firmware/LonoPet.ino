#include <Arduino.h>
#include <Wire.h>
#include <Preferences.h>
#include <LovyanGFX.hpp>
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_MAX1704X.h>
#include <Adafruit_NeoPixel.h>

// 1. PIN DEFINITIONS (Update to match your KiCad schematic)
#define PIN_I2C_SDA     8
#define PIN_I2C_SCL     9

#define PIN_LCD_MOSI    11
#define PIN_LCD_SCLK    12
#define PIN_LCD_CS      10
#define PIN_LCD_DC      13
#define PIN_LCD_RST     14
#define PIN_LCD_BL      21

#define PIN_BTN_UP      4
#define PIN_BTN_DOWN    5
#define PIN_BTN_LEFT    6
#define PIN_BTN_RIGHT   7
#define PIN_BTN_A       15
#define PIN_BTN_B       16

#define PIN_RGB_LED     48
#define PIN_BUZZER      17


// 2. DISPLAY CONFIGURATION (LovyanGFX for 2" 240x320 ST7789)
class LGFX : public lgfx::LGFX_Device {
  lgfx::Panel_ST7789  _panel_instance;
  lgfx::Bus_SPI       _bus_instance;
  lgfx::Light_PWM     _light_instance;

public:
  LGFX(void) {
    {
      auto cfg = _bus_instance.config();
      cfg.spi_host = SPI2_HOST;
      cfg.spi_mode = 0;
      cfg.freq_write = 40000000;
      cfg.freq_read  = 16000000;
      cfg.spi_3wire  = true;
      cfg.use_lock   = true;
      cfg.dma_channel = SPI_DMA_CH_AUTO;
      cfg.pin_sclk = PIN_LCD_SCLK;
      cfg.pin_mosi = PIN_LCD_MOSI;
      cfg.pin_miso = -1;
      cfg.pin_dc   = PIN_LCD_DC;
      _bus_instance.config(cfg);
      _panel_instance.setBus(&_bus_instance);
    }
    {
      auto cfg = _panel_instance.config();
      cfg.pin_cs           = PIN_LCD_CS;
      cfg.pin_rst          = PIN_LCD_RST;
      cfg.pin_busy         = -1;
      cfg.panel_width      = 240;
      cfg.panel_height     = 320;
      cfg.offset_x         = 0;
      cfg.offset_y         = 0;
      cfg.offset_rotation  = 0;
      cfg.invert           = true;
      cfg.rgb_order        = false;
      cfg.dlen_16bit       = false;
      cfg.bus_shared       = false;
      _panel_instance.config(cfg);
    }
    {
      auto cfg = _light_instance.config();
      cfg.pin_bl = PIN_LCD_BL;
      cfg.invert = false;
      cfg.freq   = 44100;
      cfg.pwm_channel = 7;
      _light_instance.config(cfg);
      _panel_instance.setLight(&_light_instance);
    }
    setPanel(&_panel_instance);
  }
};

LGFX tft;
LGFX_Sprite canvas(&tft);

// 3. PERIPHERALS & STATE
Adafruit_MPU6050 mpu;
Adafruit_MAX17048 maxlipo;
Adafruit_NeoPixel pixel(1, PIN_RGB_LED, NEO_GRB + NEO_KHZ800);
Preferences prefs;

bool hasMPU = false;
bool hasMAX = false;

enum MenuAction {
  MENU_FEED = 0,
  MENU_PLAY,
  MENU_SLEEP,
  MENU_CLEAN,
  MENU_COUNT
};

const char* menuNames[MENU_COUNT] = { "FEED", "PLAY", "SLEEP", "CLEAN" };

struct PetState {
  int hunger = 80;
  int happiness = 80;
  int energy = 90;
  int hygiene = 100;
  bool isSleeping = false;
  bool isDizzy = false;
  uint32_t ageMinutes = 0;
} pet;

int selectedMenu = 0;
float batteryPct = 100.0f;
unsigned long lastTickMs = 0;
unsigned long lastAnimMs = 0;
unsigned long dizzyUntilMs = 0;
int animFrame = 0;

const int btnPins[6] = { PIN_BTN_UP, PIN_BTN_DOWN, PIN_BTN_LEFT, PIN_BTN_RIGHT, PIN_BTN_A, PIN_BTN_B };
bool lastBtnState[6] = { HIGH, HIGH, HIGH, HIGH, HIGH, HIGH };
unsigned long lastDebounceMs[6] = { 0 };

// 4. AUDIO, LED & STORAGE
void playTone(int freq, int durationMs) {
  tone(PIN_BUZZER, freq, durationMs);
}

void playSfxConfirm() {
  playTone(880, 60);
  delay(65);
  playTone(1320, 90);
}

void playSfxMove() {
  playTone(520, 30);
}

void playSfxShake() {
  for (int i = 0; i < 3; i++) {
    playTone(600 + i * 200, 40);
    delay(45);
  }
}

void updateStatusLED() {
  if (pet.isDizzy) {
    pixel.setPixelColor(0, pixel.Color(40, 0, 40));
  } else if (pet.isSleeping) {
    pixel.setPixelColor(0, pixel.Color(0, 0, 35));
  } else if (pet.hunger < 30 || pet.happiness < 30) {
    pixel.setPixelColor(0, pixel.Color(45, 0, 0));
  } else {
    pixel.setPixelColor(0, pixel.Color(0, 35, 10));
  }
  pixel.show();
}

void savePet() {
  prefs.begin("lonopet", false);
  prefs.putInt("hunger", pet.hunger);
  prefs.putInt("happy", pet.happiness);
  prefs.putInt("energy", pet.energy);
  prefs.putInt("hygiene", pet.hygiene);
  prefs.putBool("sleep", pet.isSleeping);
  prefs.putUInt("age", pet.ageMinutes);
  prefs.end();
}

void loadPet() {
  prefs.begin("lonopet", true);
  pet.hunger = prefs.getInt("hunger", 80);
  pet.happiness = prefs.getInt("happy", 80);
  pet.energy = prefs.getInt("energy", 90);
  pet.hygiene = prefs.getInt("hygiene", 100);
  pet.isSleeping = prefs.getBool("sleep", false);
  pet.ageMinutes = prefs.getUInt("age", 0);
  prefs.end();
}

// 5. INPUT & GAME LOGIC
void executeMenuAction(int action) {
  if (pet.isSleeping && action != MENU_SLEEP) {
    pet.isSleeping = false;
    playSfxConfirm();
    return;
  }

  switch (action) {
    case MENU_FEED:
      pet.hunger = min(100, pet.hunger + 20);
      pet.hygiene = max(0, pet.hygiene - 5);
      playSfxConfirm();
      break;
    case MENU_PLAY:
      if (pet.energy >= 15) {
        pet.happiness = min(100, pet.happiness + 20);
        pet.energy = max(0, pet.energy - 15);
        pet.hunger = max(0, pet.hunger - 10);
        playSfxConfirm();
      } else {
        playTone(220, 150);
      }
      break;
    case MENU_SLEEP:
      pet.isSleeping = !pet.isSleeping;
      playSfxConfirm();
      break;
    case MENU_CLEAN:
      pet.hygiene = 100;
      pet.happiness = min(100, pet.happiness + 5);
      playSfxConfirm();
      break;
  }
  savePet();
  updateStatusLED();
}

void pollButtons() {
  for (int i = 0; i < 6; i++) {
    bool reading = digitalRead(btnPins[i]);
    if (reading != lastBtnState[i] && (millis() - lastDebounceMs[i]) > 140) {
      lastDebounceMs[i] = millis();
      if (reading == LOW) {
        if (i == 2) {
          selectedMenu = (selectedMenu - 1 + MENU_COUNT) % MENU_COUNT;
          playSfxMove();
        } else if (i == 3) {
          selectedMenu = (selectedMenu + 1) % MENU_COUNT;
          playSfxMove();
        } else if (i == 4) {
          executeMenuAction(selectedMenu);
        } else if (i == 5 && pet.isSleeping) {
          pet.isSleeping = false;
          playSfxMove();
        }
      }
    }
    lastBtnState[i] = reading;
  }
}

void pollIMU() {
  if (!hasMPU) return;
  sensors_event_t a, g, temp;
  mpu.getEvent(&a, &g, &temp);

  float accelMag = sqrt(a.acceleration.x * a.acceleration.x +
                        a.acceleration.y * a.acceleration.y +
                        a.acceleration.z * a.acceleration.z);

  if (accelMag > 22.0f && !pet.isDizzy) {
    pet.isDizzy = true;
    pet.isSleeping = false;
    pet.happiness = min(100, pet.happiness + 5);
    dizzyUntilMs = millis() + 2500;
    playSfxShake();
    updateStatusLED();
  }
}

// 6. DISPLAY RENDERING
void drawStatBar(int x, int y, int w, int h, int val, uint16_t color, const char* label) {
  canvas.setTextColor(TFT_WHITE);
  canvas.setTextSize(1);
  canvas.setCursor(x, y - 10);
  canvas.print(label);

  canvas.drawRect(x, y, w, h, TFT_LIGHTGREY);
  int fillW = map(constrain(val, 0, 100), 0, 100, 0, w - 2);
  canvas.fillRect(x + 1, y + 1, fillW, h - 2, color);
}

void drawPetCharacter(int cx, int cy) {
  int bobOffset = (animFrame % 2 == 0) ? 0 : -4;
  if (pet.isSleeping) bobOffset = 4;
  cy += bobOffset;

  uint16_t bodyColor = pet.isDizzy ? TFT_MAGENTA : (pet.isSleeping ? TFT_SKYBLUE : TFT_GREENYELLOW);
  canvas.fillRoundRect(cx - 42, cy - 35, 84, 70, 24, bodyColor);
  canvas.drawRoundRect(cx - 42, cy - 35, 84, 70, 24, TFT_WHITE);

  canvas.fillTriangle(cx - 35, cy - 30, cx - 22, cy - 52, cx - 10, cy - 33, bodyColor);
  canvas.fillTriangle(cx + 35, cy - 30, cx + 22, cy - 52, cx + 10, cy - 33, bodyColor);

  if (pet.isSleeping) {
    canvas.drawLine(cx - 24, cy - 5, cx - 10, cy - 5, TFT_BLACK);
    canvas.drawLine(cx + 10, cy - 5, cx + 24, cy - 5, TFT_BLACK);
    canvas.setTextColor(TFT_CYAN);
    canvas.setTextSize(2);
    canvas.setCursor(cx + 46, cy - 45 - (animFrame * 4));
    canvas.print("Zzz");
  } else if (pet.isDizzy) {
    canvas.drawLine(cx - 24, cy - 12, cx - 12, cy, TFT_BLACK);
    canvas.drawLine(cx - 12, cy - 12, cx - 24, cy, TFT_BLACK);
    canvas.drawLine(cx + 12, cy - 12, cx + 24, cy, TFT_BLACK);
    canvas.drawLine(cx + 24, cy - 12, cx + 12, cy, TFT_BLACK);
    canvas.drawCircle(cx, cy + 14, 6, TFT_BLACK);
  } else {
    canvas.fillCircle(cx - 18, cy - 6, 6, TFT_BLACK);
    canvas.fillCircle(cx + 18, cy - 6, 6, TFT_BLACK);
    canvas.fillCircle(cx - 20, cy - 8, 2, TFT_WHITE);
    canvas.fillCircle(cx + 16, cy - 8, 2, TFT_WHITE);

    if (pet.hunger < 30 || pet.happiness < 30) {
      canvas.drawArc(cx, cy + 20, 10, 8, 200, 340, TFT_BLACK);
    } else {
      canvas.drawArc(cx, cy + 10, 10, 8, 20, 160, TFT_BLACK);
    }
  }
}

void renderUI() {
  canvas.fillSprite(0x10A2);

  canvas.fillRect(0, 0, 240, 26, 0x2124);
  canvas.setTextColor(TFT_WHITE);
  canvas.setTextSize(2);
  canvas.setCursor(8, 5);
  canvas.print("LonoPet");

  canvas.setTextSize(1);
  canvas.setCursor(165, 9);
  canvas.printf("BAT:%3.0f%%", batteryPct);

  drawStatBar(14, 46, 98, 10, pet.hunger, TFT_ORANGE, "HUNGER");
  drawStatBar(128, 46, 98, 10, pet.happiness, TFT_PINK, "HAPPY");
  drawStatBar(14, 72, 98, 10, pet.energy, TFT_CYAN, "ENERGY");
  drawStatBar(128, 72, 98, 10, pet.hygiene, TFT_GREEN, "CLEAN");

  canvas.drawRoundRect(12, 92, 216, 168, 12, 0x3186);
  drawPetCharacter(120, 180);

  int btnW = 54;
  for (int i = 0; i < MENU_COUNT; i++) {
    int bx = 8 + i * (btnW + 3);
    int by = 272;
    bool active = (i == selectedMenu);

    canvas.fillRoundRect(bx, by, btnW, 38, 6, active ? TFT_YELLOW : 0x2945);
    canvas.setTextColor(active ? TFT_BLACK : TFT_WHITE);
    canvas.setTextSize(1);
    int textOffset = (btnW - strlen(menuNames[i]) * 6) / 2;
    canvas.setCursor(bx + textOffset, by + 15);
    canvas.print(menuNames[i]);
  }

  canvas.pushSprite(0, 0);
}

// 7. SETUP & LOOP
void setup() {
  Serial.begin(115200);

  for (int i = 0; i < 6; i++) {
    pinMode(btnPins[i], INPUT_PULLUP);
  }

  pixel.begin();
  pixel.setBrightness(40);
  pinMode(PIN_BUZZER, OUTPUT);

  Wire.begin(PIN_I2C_SDA, PIN_I2C_SCL);
  hasMPU = mpu.begin();
  if (hasMPU) {
    mpu.setAccelerometerRange(MPU6050_RANGE_8_G);
    mpu.setFilterBandwidth(MPU6050_BAND_21_HZ);
  }
  hasMAX = maxlipo.begin();

  tft.init();
  tft.setRotation(0);
  tft.setBrightness(200);
  canvas.createSprite(240, 320);

  loadPet();
  updateStatusLED();
  playSfxConfirm();
}

void loop() {
  unsigned long now = millis();

  pollButtons();
  pollIMU();

  if (pet.isDizzy && now > dizzyUntilMs) {
    pet.isDizzy = false;
    updateStatusLED();
  }

  if (now - lastAnimMs >= 500) {
    lastAnimMs = now;
    animFrame = (animFrame + 1) % 4;
    if (hasMAX) {
      batteryPct = constrain(maxlipo.cellPercent(), 0.0f, 100.0f);
    }
    renderUI();
  }

  if (now - lastTickMs >= 30000) {
    lastTickMs = now;
    if (pet.isSleeping) {
      pet.energy = min(100, pet.energy + 8);
      pet.hunger = max(0, pet.hunger - 1);
      if (pet.energy >= 100) pet.isSleeping = false;
    } else {
      pet.hunger = max(0, pet.hunger - 2);
      pet.happiness = max(0, pet.happiness - 2);
      pet.energy = max(0, pet.energy - 1);
      pet.hygiene = max(0, pet.hygiene - 1);
    }
    savePet();
    updateStatusLED();
  }
}
