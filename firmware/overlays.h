#pragma once
// ============================================================
//  Overlays
// ============================================================
void showToast(const String& s) {
  toastText = s;
  toastUntil = millis() + 1200;
  tft.fillRoundRect(60, 2, 200, 22, 8, C_BLUE);
  centerText(s, 160, 9, 1, C_TEXT);
}

void showVolume() {
  volUntil = millis() + 1500;
  tft.fillRoundRect(30, 196, 260, 40, 10, C_CARD);
  tft.drawRoundRect(30, 196, 260, 40, 10, C_BLUE);
  tft.setTextSize(1);
  tft.setTextColor(C_TEXT);
  tft.setCursor(42, 204);
  tft.print(muted ? "Volume (mudo)" : "Volume " + String(volume) + "%");
  tft.fillRoundRect(42, 218, 236, 8, 4, C_BG);
  tft.fillRoundRect(42, 218, max(8, 236 * volume / 100), 8, 4, muted ? C_RED : C_BLUE);
}
