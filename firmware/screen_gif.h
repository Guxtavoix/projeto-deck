#pragma once
// ============================================================
//  Tela: Descanso (GIF)
// ============================================================
// Desenha uma linha do GIF (callback da biblioteca AnimatedGIF)
void GIFDraw(GIFDRAW *pDraw) {
  uint16_t line[320];
  uint8_t *s = pDraw->pPixels;
  uint16_t *pal = pDraw->pPalette;
  int w = pDraw->iWidth;
  int y = gifY + pDraw->iY + pDraw->y;
  int x0 = gifX + pDraw->iX;
  if (w > 320) w = 320;

  if (pDraw->ucDisposalMethod == 2) {
    for (int x = 0; x < w; x++)
      if (s[x] == pDraw->ucTransparent) s[x] = pDraw->ucBackground;
    pDraw->ucHasTransparency = 0;
  }

  tft.startWrite();
  if (pDraw->ucHasTransparency) {
    // pula os pixels transparentes, desenha so os trechos visiveis
    int x = 0;
    while (x < w) {
      while (x < w && s[x] == pDraw->ucTransparent) x++;
      int start = x, n = 0;
      while (x < w && s[x] != pDraw->ucTransparent) line[n++] = pal[s[x++]];
      if (n) { tft.setAddrWindow(x0 + start, y, n, 1); tft.writePixels(line, n); }
    }
  } else {
    for (int x = 0; x < w; x++) line[x] = pal[s[x]];
    tft.setAddrWindow(x0, y, w, 1);
    tft.writePixels(line, w);
  }
  tft.endWrite();
}

void drawGifClock(bool force) {
  struct tm t;
  if (!getLocalTime(&t, 10)) return;
  if (!force && t.tm_min == gifMinute) return;
  gifMinute = t.tm_min;
  char hm[6];
  strftime(hm, sizeof(hm), "%H:%M", &t);
  tft.fillRect(240, 214, 76, 22, C_NIGHT);
  tft.setTextSize(2);
  tft.setTextColor(0x7BCF);
  tft.setCursor(252, 218);
  tft.print(hm);
}

void startGifScreen() {
  tft.fillScreen(C_NIGHT);
  gifX = (320 - SLEEP_GIF_W) / 2;
  gifY = (240 - SLEEP_GIF_H) / 2 - 8;
  gif.close();
  gif.open((uint8_t *)SLEEP_GIF, SLEEP_GIF_LEN, GIFDraw);
  nextGifFrame = 0;
  drawGifClock(true);
  setLed(0, 0, 25);                    // LED bem fraquinho no descanso
}

void updateGif() {
  if (millis() < nextGifFrame) return;
  int delayMs = 100;
  int r = gif.playFrame(false, &delayMs);
  if (r == 0) gif.reset();             // terminou: recomeca o loop
  if (r < 0) { gif.reset(); delayMs = 200; }
  nextGifFrame = millis() + max(delayMs, 40);
  drawGifClock(false);
}

// sai do descanso; retorna true se a acao deve ser ignorada
bool wakeUp() {
  lastInput = millis();
  if (screen != SCR_GIF) return false;
  screen = wakeScreen;
  needRedraw = true;
  return true;
}
