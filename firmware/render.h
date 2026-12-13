#pragma once
// ============================================================
//  Desenho completo da tela atual
// ============================================================
void redrawAll() {
  tft.fillScreen(C_BG);
  drawHeader();
  if (screen == SCR_HOME) { drawHomeTime(true); drawHomeWeather(); }
  if (screen == SCR_PC)   { drawPcBars(); drawNowPlaying(); }
  if (screen == SCR_DECK) { drawDeck(); }
  if (screen == SCR_GIF)  { startGifScreen(); needRedraw = false; return; }
  needRedraw = false;
}
