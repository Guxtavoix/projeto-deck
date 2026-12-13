#pragma once
// ============================================================
//  Tela: PC
// ============================================================
void drawBarRow(int y, const char* label, float pct, float temp, uint16_t barColor) {
  tft.fillRect(10, y, 300, 34, C_BG);
  tft.setTextSize(2);
  tft.setTextColor(C_TEXT);
  tft.setCursor(14, y);
  tft.print(label);
  tft.setCursor(70, y);
  tft.print(String((int)pct) + "%");
  if (temp > 0) {
    tft.setTextColor(tempColor(temp));
    tft.setCursor(250, y);
    tft.print(String((int)temp));
    drawDegree(tft.getCursorX() + 4, y + 2, 2, tempColor(temp));
  }
  tft.fillRoundRect(14, y + 22, 292, 8, 4, C_CARD);
  tft.fillRoundRect(14, y + 22, max(8, (int)(292 * pct / 100.0)), 8, 4, barColor);
}

void drawPcBars() {
  drawBarRow(38,  "CPU", cpu, cpuT, C_BLUE);
  drawBarRow(78,  "GPU", gpu, gpuT, C_BLUE);
  drawBarRow(118, "RAM", ram, 0,    C_ORANGE);
}

void drawNowPlaying() {
  int y = 162;
  tft.fillRoundRect(10, y, 300, 68, 10, C_CARD);
  // "capa"
  tft.fillRoundRect(20, y + 10, 48, 48, 6, 0x6A1F);
  tft.fillCircle(44, y + 34, 10, C_CARD);
  tft.setTextSize(1);
  tft.setTextColor(C_MUTED);
  tft.setCursor(80, y + 12);
  tft.print(playing ? "Tocando agora" : "Pausado");
  tft.setTextSize(2);
  tft.setTextColor(C_TEXT);
  tft.setCursor(80, y + 26);
  tft.print(songs[song][0]);
  tft.setTextSize(1);
  tft.setTextColor(C_MUTED);
  tft.setCursor(80, y + 48);
  tft.print(songs[song][1]);
  // icone play/pause
  if (playing) {
    tft.fillRect(280, y + 24, 5, 20, C_TEXT);
    tft.fillRect(290, y + 24, 5, 20, C_TEXT);
  } else {
    tft.fillTriangle(280, y + 22, 280, y + 46, 298, y + 34, C_TEXT);
  }
}
