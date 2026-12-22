// Standalone display-only UI demo for ESP32-WROOM-32 + ST7789 170x320.
// Kept outside boards/ and NOT wired into Bruce firmware.
// Configure TFT_eSPI with the pin mapping in connections.md before compiling.
#include <Arduino.h>
#include <TFT_eSPI.h>

namespace DisplayDemo {
TFT_eSPI tft;
static const uint16_t BG = TFT_BLACK, PANEL = 0x18E3, ACCENT = 0x07FF, MUTED = 0x8410;
static const char *items[] = {"Display test", "System info", "About"};
static constexpr size_t ITEM_COUNT = sizeof(items) / sizeof(items[0]);
static size_t selected = 0;

void draw() {
  tft.fillScreen(BG);
  tft.fillRect(0, 0, 170, 34, PANEL);
  tft.setTextColor(TFT_WHITE, PANEL);
  tft.setTextSize(2);
  tft.setCursor(8, 9);
  tft.print("ESP32 UI");
  tft.setTextSize(1);
  tft.setTextColor(MUTED, BG);
  tft.setCursor(8, 44);
  tft.print("ST7789 170x320");

  for (size_t i = 0; i < ITEM_COUNT; ++i) {
    const int y = 72 + static_cast<int>(i) * 42;
    const bool active = i == selected;
    tft.fillRoundRect(6, y, 158, 34, 5, active ? ACCENT : PANEL);
    tft.setTextColor(active ? TFT_BLACK : TFT_WHITE, active ? ACCENT : PANEL);
    tft.setTextSize(2);
    tft.setCursor(14, y + 9);
    tft.print(items[i]);
  }
  tft.setTextSize(1);
  tft.setTextColor(MUTED, BG);
  tft.setCursor(8, 300);
  tft.print("Display-only demo");
}

void begin() {
  tft.init();
  tft.setRotation(0);
  draw();
}
void selectNext() { selected = (selected + 1) % ITEM_COUNT; draw(); }
void selectPrevious() { selected = (selected + ITEM_COUNT - 1) % ITEM_COUNT; draw(); }
} // namespace DisplayDemo

// Call DisplayDemo::begin() from setup().
// Optional: call selectNext()/selectPrevious() from a harmless button handler.
