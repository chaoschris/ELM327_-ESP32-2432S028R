#include <BluetoothSerial.h>
#include <Arduino_GFX_Library.h>
#include "ELMduino.h"
#include "config.h"

// --- Farbdefinitionen (RGB565 für alle Arduino_GFX Versionen kompatibel) ---
#define BLACK     0x0000
#define WHITE     0xFFFF
#define RED       0xF800
#define GREEN     0x07E0
#define CYAN      0x07FF
#define YELLOW    0xFFE0
#define ORANGE    0xFD20
#define DARKGREY  0x7BEF
#define LIGHTGREY 0xC618

// --- Globale Objekte ---
BluetoothSerial SerialBT;
ELM327 myELM327;

Arduino_DataBus *bus = new Arduino_ESP32SPI(TFT_DC, TFT_CS, TFT_SCK, TFT_MOSI, TFT_MISO);
Arduino_GFX *gfx = new Arduino_ILI9341(bus, GFX_NOT_DEFINED, TFT_ROTATION);

// --- Struktur für eine Dashboard-Kachel ---
struct GaugeTile {
  int x;
  int y;
  int w;
  int h;
  const char* title;
  const char* unit;
  int decimals;
  float lastValue;
};

// 8 Kacheln im 4x2 Raster für 320x240 Pixel (Breite: 75 px, Höhe: 112 px)
GaugeTile tiles[8] = {
  // Obere Reihe (y = 5)
  { 4,   5, 75, 112, "DREHZ.",  "U/min", 0, -999 }, // 0
  { 83,  5, 75, 112, "TEMPO",   "km/h",  0, -999 }, // 1
  { 162, 5, 75, 112, "WASSER",  "Grad",  0, -999 }, // 2
  { 241, 5, 75, 112, "LAST",    "%",     0, -999 }, // 3

  // Untere Reihe (y = 123)
  { 4,   123, 75, 112, "LADE.", "bar",   1, -999 }, // 4 (Relativer Ladedruck)
  { 83,  123, 75, 112, "LUFT",  "Grad",  0, -999 }, // 5 (Ansaugluft-Temp)
  { 162, 123, 75, 112, "RAIL",  "bar",   0, -999 }, // 6 (Common-Rail-Druck)
  { 241, 123, 75, 112, "BATT.", "Volt",  1, -999 }  // 7 (Batteriespannung)
};

int currentStep = 0;

void drawDashboardLayout() {
  gfx->fillScreen(BLACK);

  for (int i = 0; i < 8; i++) {
    gfx->drawRoundRect(tiles[i].x, tiles[i].y, tiles[i].w, tiles[i].h, 5, DARKGREY);
    gfx->drawFastHLine(tiles[i].x, tiles[i].y + 20, tiles[i].w, DARKGREY);

    gfx->setTextSize(1);
    gfx->setTextColor(CYAN);
    gfx->setCursor(tiles[i].x + 6, tiles[i].y + 6);
    gfx->print(tiles[i].title);

    gfx->setTextColor(LIGHTGREY);
    gfx->setCursor(tiles[i].x + 6, tiles[i].y + tiles[i].h - 14);
    gfx->print(tiles[i].unit);
  }
}

void updateTile(int index, float val, uint16_t color) {
  if (tiles[index].decimals == 0 && (int)val == (int)tiles[index].lastValue) return;
  if (tiles[index].decimals > 0 && abs(val - tiles[index].lastValue) < 0.09) return;

  tiles[index].lastValue = val;

  int boxX = tiles[index].x + 3;
  int boxY = tiles[index].y + 32;
  int boxW = tiles[index].w - 6;
  int boxH = 45;

  gfx->fillRect(boxX, boxY, boxW, boxH, BLACK);

  gfx->setCursor(boxX + 4, boxY + 12);
  gfx->setTextSize(2);
  gfx->setTextColor(color);

  if (tiles[index].decimals == 0) {
    gfx->print((int)val);
  } else {
    gfx->print(val, tiles[index].decimals);
  }
}

void setup() {
  Serial.begin(115200);

  pinMode(TFT_BL, OUTPUT);
  digitalWrite(TFT_BL, HIGH);

  gfx->begin();
  gfx->fillScreen(BLACK);
  gfx->setTextSize(2);
  gfx->setTextColor(WHITE);
  gfx->setCursor(15, 30);
  gfx->println("Suche ELM327 BT...");

  SerialBT.begin(ESP_DEVICE_NAME, true);
  SerialBT.setPin(ELM_BT_PIN, 4);

  if (!SerialBT.connect(ELM_BT_NAME)) {
    gfx->setTextColor(RED);
    gfx->setCursor(15, 80);
    gfx->println("BT-Fehler!");
    while (1) delay(100);
  }

  gfx->setCursor(15, 80);
  gfx->println("BT OK! W169 CAN...");

  if (!myELM327.begin(SerialBT, false, OBD_TIMEOUT_MS, OBD_PROTOCOL)) {
    gfx->setTextColor(RED);
    gfx->setCursor(15, 130);
    gfx->println("ELM327 antwortet nicht!");
    while (1) delay(100);
  }

  drawDashboardLayout();
}

void loop() {
  switch (currentStep) {
    case 0:
    case 5: { // Kachel 0: Drehzahl
      float val = myELM327.rpm();
      if (myELM327.nb_rx_state == ELM_SUCCESS) {
        updateTile(0, val, (val > WARN_RPM_MAX) ? RED : GREEN);
        currentStep++;
      } else if (myELM327.nb_rx_state != ELM_GETTING_MSG) currentStep++;
      break;
    }
    case 1:
    case 6: { // Kachel 1: Tempo
      float val = myELM327.kph();
      if (myELM327.nb_rx_state == ELM_SUCCESS) {
        updateTile(1, val, WHITE);
        currentStep++;
      } else if (myELM327.nb_rx_state != ELM_GETTING_MSG) currentStep++;
      break;
    }
    case 2: { // Kachel 2: Kühlwasser
      float val = myELM327.engineCoolantTemp();
      if (myELM327.nb_rx_state == ELM_SUCCESS) {
        updateTile(2, val, (val > WARN_COOLANT_MAX) ? RED : ORANGE);
        currentStep++;
      } else if (myELM327.nb_rx_state != ELM_GETTING_MSG) currentStep++;
      break;
    }
    case 3: { // Kachel 3: Motorlast
      float val = myELM327.engineLoad();
      if (myELM327.nb_rx_state == ELM_SUCCESS) {
        updateTile(3, val, (val > WARN_LOAD_MAX) ? YELLOW : WHITE);
        currentStep++;
      } else if (myELM327.nb_rx_state != ELM_GETTING_MSG) currentStep++;
      break;
    }
    case 4: { // Kachel 4: Relativer Ladedruck in bar
      float absKpa = myELM327.manifoldPressure();
      if (myELM327.nb_rx_state == ELM_SUCCESS) {
        float boostBar = (absKpa - ATMOSPHERIC_KPA) / 100.0;
        if (boostBar < 0.0) boostBar = 0.0;
        uint16_t col = (boostBar > WARN_BOOST_HIGH) ? CYAN : WHITE;
        updateTile(4, boostBar, col);
        currentStep++;
      } else if (myELM327.nb_rx_state != ELM_GETTING_MSG) currentStep++;
      break;
    }
    case 7: { // Kachel 5: Ansauglufttemperatur
      float val = myELM327.intakeAirTemp();
      if (myELM327.nb_rx_state == ELM_SUCCESS) {
        updateTile(5, val, WHITE);
        currentStep++;
      } else if (myELM327.nb_rx_state != ELM_GETTING_MSG) currentStep++;
      break;
    }
    case 8: { // Kachel 6: Common-Rail-Druck (Umrechnung kPa -> bar)
      float rawKpa = myELM327.fuelRailGuagePressure();
      if (myELM327.nb_rx_state == ELM_SUCCESS) {
        float bar = rawKpa / 100.0;
        uint16_t col = (bar > WARN_RAIL_HIGH) ? YELLOW : WHITE;
        updateTile(6, bar, col);
        currentStep++;
      } else if (myELM327.nb_rx_state != ELM_GETTING_MSG) currentStep++;
      break;
    }
    case 9: { // Kachel 7: Batteriespannung
      float val = myELM327.batteryVoltage();
      if (myELM327.nb_rx_state == ELM_SUCCESS) {
        updateTile(7, val, (val < WARN_BATT_MIN) ? RED : GREEN);
        currentStep = 0;
      } else if (myELM327.nb_rx_state != ELM_GETTING_MSG) currentStep = 0;
      break;
    }
  }
}
