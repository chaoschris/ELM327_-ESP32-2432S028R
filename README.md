# Mercedes W169 (180 CDI) OBD2 Live-Dashboard für ESP32-2432S028R (CYD)

Ein kompaktes, flackerfreies 8-Kachel-Echtzeit-Dashboard für den **Mercedes-Benz A 180 CDI (W169, Motor OM 640)** auf Basis des **ESP32-2432S028R („Cheap Yellow Display“)** und eines **Bluetooth-ELM327-Adapters**.

## Funktionen
- **8 Messwerte gleichzeitig (4×2 Raster auf 320×240 px):**
  1. **Drehzahl** (`U/min`) – mit visueller Schalt-/Drehzahlwarnung ab 4.000 U/min
  2. **Geschwindigkeit** (`km/h`)
  3. **Kühlmitteltemperatur** (`°C`) – mit Warnfarbe ab 105 °C
  4. **Motorlast** (`%`)
  5. **Relativer Ladedruck** (`bar`) – berechnet aus dem Absolutdruck abzüglich 100 kPa Umgebungsdruck
  6. **Ansauglufttemperatur** (`°C`)
  7. **Common-Rail-Druck** (`bar`) – umgerechnet von kPa in bar
  8. **Batteriespannung** (`Volt`) – mit Unterspannungswarnung unter 12,2 V
- **Optimiertes OBD2-Polling:** Drehzahl und Geschwindigkeit werden priorisiert abgefragt; feste Nutzung des W169-Diagnoseprotokolls (`ISO 15765-4 CAN, 11-Bit, 500 kBaud`) für schnellen Verbindungsaufbau.
- **Flackerfreie Darstellung:** Einzelne Kacheln werden nur dann neu gezeichnet, wenn sich der Messwert tatsächlich geändert hat.

## Benötigte Hardware
- **Display-Board:** ESP32-2432S028R (2,8" ILI9341 SPI TFT, 320×240 Pixel)
- **OBD2-Adapter:** ELM327 mit **Bluetooth Classic (SPP)** (z. B. Standard BT 2.0/3.0 Adapter)
- **Stromversorgung:** 12V-auf-5V USB-KFZ-Adapter (Micro-USB / USB-C je nach CYD-Revision)

## Installation & Einrichtung

### 1. Arduino IDE vorbereiten
1. Installiere das **ESP32 Board-Paket** über den Boardverwalter (`esp32` von Espressif Systems).
2. Installiere über den Bibliotheksverwalter (*Sketch → Bibliothek einbinden → Bibliotheken verwalten*) folgende Bibliotheken:
   - **GFX Library for Arduino** (von *Moon On Our Nation*)
   - **ELMduino** (von *PowerBroker2*)

### 2. Board-Einstellungen in der Arduino IDE
- **Board:** `ESP32 Dev Module`
- **Upload Speed:** `921600` (bei Problemen `115200`)
- **Partition Scheme:** `Default 4MB with spiffs` (oder `Huge APP`)

### 3. Konfiguration anpassen
Öffne die Datei `w169_obd2_dashboard/config.h` und passe bei Bedarf den Bluetooth-Namen (`ELM_BT_NAME`) sowie die PIN (`ELM_BT_PIN`) deines Adapters an.

## Hinweise zum Fahrzeug (Mercedes W169)
- Die OBD2-Buchse befindet sich im Fahrerfußraum links oberhalb der Pedale hinter einer Abdeckklappe.
- Bei sehr frühen Vor-Mopf-Modellen (Baujahr 2004/2005) kann in `config.h` das Protokoll auf `AUTOMATIC` geändert werden, falls die CAN-Verbindung nicht sofort zustande kommt.

## Lizenz
Dieses Projekt steht unter der MIT-Lizenz – siehe [LICENSE](LICENSE).
