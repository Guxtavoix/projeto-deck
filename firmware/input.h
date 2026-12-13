#pragma once
// ============================================================
//  Entradas
// ============================================================
void doKeyAction(int i) {
  activeKey = i;
  showToast(String("Atalho: ") + KEY_NAMES[i]);
  uint16_t c = KEY_COLORS[i];
  setLed(((c >> 11) & 0x1F) << 3, ((c >> 5) & 0x3F) << 2, (c & 0x1F) << 3);

  // Na placa real, aqui vai o envio USB HID (atalho de teclado pro PC)
  if (i == 1) { playing = !playing; if (screen == SCR_PC) drawNowPlaying(); }
  if (i == 2) { song = (song + 1) % 3; playing = true; if (screen == SCR_PC) drawNowPlaying(); }
  if (screen == SCR_DECK) drawDeckTile(i);
  Serial.printf("Tecla %d: %s\n", i + 1, KEY_NAMES[i]);
}

void readKeys() {
  for (int i = 0; i < 6; i++) {
    bool s = digitalRead(KEY_PINS[i]);
    if (s != keyLast[i] && millis() - keyTime[i] > 40) {
      keyTime[i] = millis();
      keyLast[i] = s;
      if (s == LOW) { if (!wakeUp()) doKeyAction(i); }
      else if (activeKey == i) {
        activeKey = -1;
        if (screen == SCR_DECK) drawDeckTile(i);
        updateStatusLed();
      }
    }
  }
}

void readEncoder() {
  int clk = digitalRead(ENC_CLK);
  if (clk != encLastClk && clk == LOW && wakeUp()) {
    encLastClk = clk;
    return;
  }
  if (clk != encLastClk && clk == LOW) {
    if (digitalRead(ENC_DT) == HIGH) volume = min(100, volume + 5);
    else                             volume = max(0, volume - 5);
    muted = false;
    showVolume();
    drawHeader();
  }
  encLastClk = clk;

  // botao do encoder: clique curto = proxima tela, segurar = mute
  bool sw = digitalRead(ENC_SW);
  if (sw == LOW && swLast == HIGH) swDownAt = millis();
  if (sw == HIGH && swLast == LOW) {
    unsigned long held = millis() - swDownAt;
    if (screen == SCR_GIF) {           // clique no descanso: volta pro inicio
      lastInput = millis();
      screen = SCR_HOME;
      needRedraw = true;
      swLast = sw;
      return;
    }
    lastInput = millis();
    if (held > 600) {
      muted = !muted;
      showVolume();
      updateStatusLed();
    } else if (held > 30) {
      screen = (screen + 1) % SCR_COUNT;
      if (screen == SCR_GIF) wakeScreen = SCR_DECK;
      needRedraw = true;
    }
  }
  swLast = sw;
}
