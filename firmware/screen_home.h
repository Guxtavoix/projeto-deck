#pragma once
// ============================================================
//  Tela: Inicio
// ============================================================
void drawHomeTime(bool force) {
  struct tm t;
  if (!getLocalTime(&t, 10)) {
    if (force) centerText("--:--", 160, 44, 6, C_TEXT);
    return;
  }
  if (!force && t.tm_min == lastMinute && t.tm_sec == lastSecond) return;

  if (force || t.tm_min != lastMinute) {
    tft.fillRect(0, 36, 320, 88, C_BG);
    char hm[6];
    strftime(hm, sizeof(hm), "%H:%M", &t);
    centerText(hm, 160, 44, 7, C_TEXT);

    const char* dias[] = {"Dom", "Seg", "Ter", "Qua", "Qui", "Sex", "Sab"};
    char dt[16];
    snprintf(dt, sizeof(dt), "%s, %02d/%02d", dias[t.tm_wday], t.tm_mday, t.tm_mon + 1);
    centerText(dt, 160, 104, 2, C_MUTED);
    lastMinute = t.tm_min;
  }
  // segundos: barrinha de progresso discreta
  tft.fillRect(60, 126, 200, 3, C_CARD);
  tft.fillRect(60, 126, map(t.tm_sec, 0, 59, 0, 200), 3, C_BLUE);
  lastSecond = t.tm_sec;
}

void drawHomeWeather() {
  int y = 140;
  tft.fillRoundRect(10, y, 300, 90, 10, C_CARD);
  if (wCode >= 0) drawWeatherIcon(52, y + 45, wCode);

  tft.setTextColor(C_TEXT);
  tft.setTextSize(4);
  tft.setCursor(96, y + 16);
  if (isnan(wTemp)) tft.print("--");
  else tft.print((int)round(wTemp));
  int tx = tft.getCursorX() + 6;
  drawDegree(tx, y + 20, 4, C_TEXT);
  tft.setCursor(tx + 8, y + 16);
  tft.print("C");

  tft.setTextSize(2);
  tft.setTextColor(C_MUTED);
  tft.setCursor(96, y + 56);
  tft.print(weatherText(wCode));

  tft.setTextSize(1);
  tft.setCursor(232, y + 18);
  tft.setTextColor(C_MUTED);
  tft.print("Cascavel");
  if (!isnan(wMax)) {
    tft.setCursor(232, y + 38);
    tft.setTextColor(C_ORANGE);
    tft.print("max " + String((int)round(wMax)));
    tft.setCursor(232, y + 54);
    tft.setTextColor(C_BLUE);
    tft.print("min " + String((int)round(wMin)));
  }
}
