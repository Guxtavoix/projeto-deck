#pragma once
// ============================================================
//  Utilidades de desenho
// ============================================================
void centerText(const String& s, int cx, int y, int size, uint16_t color) {
  tft.setTextSize(size);
  tft.setTextColor(color);
  int w = s.length() * 6 * size;
  tft.setCursor(cx - w / 2, y);
  tft.print(s);
}

void drawDegree(int x, int y, int r, uint16_t color) {
  tft.drawCircle(x, y, r, color);
}

void drawSun(int cx, int cy) {
  tft.fillCircle(cx, cy, 12, C_YELLOW);
  for (int i = 0; i < 8; i++) {
    float a = i * PI / 4;
    tft.drawLine(cx + cos(a) * 16, cy + sin(a) * 16, cx + cos(a) * 22, cy + sin(a) * 22, C_YELLOW);
  }
}

void drawCloud(int cx, int cy, uint16_t c) {
  tft.fillCircle(cx - 10, cy + 4, 9, c);
  tft.fillCircle(cx + 2, cy - 3, 12, c);
  tft.fillCircle(cx + 14, cy + 4, 9, c);
  tft.fillRect(cx - 10, cy + 4, 24, 9, c);
}

void drawWeatherIcon(int cx, int cy, int code) {
  if (code == 0) { drawSun(cx, cy); return; }
  if (code <= 2) { drawSun(cx - 8, cy - 8); drawCloud(cx + 4, cy + 4, 0xDEFB); return; }
  if (code <= 48) { drawCloud(cx, cy, 0xBDF7); return; }
  drawCloud(cx, cy - 4, 0x9CF3);
  uint16_t drop = (code >= 95) ? C_YELLOW : C_BLUE;
  for (int i = -1; i <= 1; i++) tft.drawLine(cx + i * 9, cy + 14, cx + i * 9 - 4, cy + 22, drop);
}

String weatherText(int code) {
  if (code < 0)  return "Carregando...";
  if (code == 0) return "Ceu limpo";
  if (code <= 2) return "Poucas nuvens";
  if (code == 3) return "Nublado";
  if (code <= 48) return "Neblina";
  if (code <= 57) return "Garoa";
  if (code <= 67) return "Chuva";
  if (code <= 77) return "Neve";
  if (code <= 82) return "Pancadas";
  return "Tempestade";
}

uint16_t tempColor(float t) {
  if (t < 60) return C_GREEN;
  if (t < 75) return C_ORANGE;
  return C_RED;
}

// ============================================================
//  Cabecalho (todas as telas)
// ============================================================
void drawHeader() {
  tft.fillRect(0, 0, 320, 26, C_BG);
  const char* names[] = {"Inicio", "PC", "Atalhos", "Descanso"};
  tft.setTextSize(1);
  tft.setTextColor(C_MUTED);
  tft.setCursor(10, 9);
  tft.print(names[screen]);

  // indicador de pagina
  for (int i = 0; i < SCR_COUNT; i++) {
    int x = 148 + i * 12;
    if (i == screen) tft.fillCircle(x, 12, 3, C_BLUE);
    else tft.drawCircle(x, 12, 3, C_MUTED);
  }

  // wifi / volume
  tft.setCursor(232, 9);
  tft.setTextColor(WiFi.status() == WL_CONNECTED ? C_GREEN : C_RED);
  tft.print("WiFi");
  tft.setCursor(268, 9);
  tft.setTextColor(muted ? C_RED : C_MUTED);
  tft.print(muted ? "MUTE" : ("V" + String(volume)).c_str());
  tft.drawFastHLine(0, 26, 320, C_LINE);
}
