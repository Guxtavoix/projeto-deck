#pragma once
// ============================================================
//  Tela: Atalhos (Stream Deck)
// ============================================================
void drawDeckTile(int i) {
  int col = i % 3, row = i / 3;
  int x = 10 + col * 102, y = 40 + row * 96;
  bool on = (i == activeKey);
  tft.fillRoundRect(x, y, 96, 88, 10, on ? KEY_COLORS[i] : C_CARD);
  tft.drawRoundRect(x, y, 96, 88, 10, KEY_COLORS[i]);
  centerText(String(i + 1), x + 48, y + 16, 3, on ? C_BG : KEY_COLORS[i]);
  centerText(KEY_NAMES[i], x + 48, y + 60, 1, on ? C_BG : C_TEXT);
}

void drawDeck() {
  for (int i = 0; i < 6; i++) drawDeckTile(i);
}
