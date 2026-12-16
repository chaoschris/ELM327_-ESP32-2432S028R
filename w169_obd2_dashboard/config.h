#ifndef CONFIG_H
#define CONFIG_H

// --- Bluetooth Einstellungen ---
#define ELM_BT_NAME      "OBDII"   // Bluetooth-Name des ELM327-Adapters (oft "OBDII" oder "V-LINK")
#define ELM_BT_PIN       "1234"    // Standard-PIN (meist "1234" oder "0000")
#define ESP_DEVICE_NAME  "W169_OBD_Display"

// --- OBD2 Protokoll (Mercedes W169 180 CDI) ---
// Standard: ISO_15765_11_BIT_500_KBAUD (schneller Start)
// Fallback für frühe 2004/2005 Modelle: AUTOMATIC
#define OBD_PROTOCOL     ISO_15765_11_BIT_500_KBAUD
#define OBD_TIMEOUT_MS   2000

// --- Display Pinout für ESP32-2432S028R (CYD) ---
#define TFT_BL   21
#define TFT_DC    2
#define TFT_CS   15
#define TFT_SCK  14
#define TFT_MOSI 13
#define TFT_MISO 12
#define TFT_ROTATION 1 // 1 = Querformat (320x240), 3 = um 180° gedreht

// --- Warnschwellenwerte (Mercedes OM 640 Diesel) ---
#define WARN_RPM_MAX       4000.0
#define WARN_COOLANT_MAX    105.0
#define WARN_LOAD_MAX        85.0
#define WARN_BOOST_HIGH       1.1
#define WARN_RAIL_HIGH     1450.0
#define WARN_BATT_MIN        12.2

// --- Umgebungsdruck-Basiswert für relativen Ladedruck (in kPa) ---
#define ATMOSPHERIC_KPA     100.0

#endif
