#pragma once
// ============================================================
//  LED RGB
// ============================================================
void setLed(int r, int g, int b) {
  analogWrite(LED_R, r);
  analogWrite(LED_G, g);
  analogWrite(LED_B, b);
}

void updateStatusLed() {
  if (activeKey >= 0) return;          // flash da tecla tem prioridade
  if (screen == SCR_GIF) return;       // no descanso fica apagadinho
  if (muted)            setLed(80, 0, 0);
  else if (cpuT >= 75)  setLed(255, 0, 0);
  else if (cpuT >= 60)  setLed(255, 90, 0);
  else                  setLed(0, 40, 120);
}
