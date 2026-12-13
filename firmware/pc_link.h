#pragma once
// ============================================================
//  Dados do PC
//  Simulados por padrao. Pra testar "dados reais", digite no
//  Serial Monitor:  PC,42,18,63,58,47   (cpu,gpu,ram,cpuT,gpuT)
// ============================================================
void readSerial() {
  if (!Serial.available()) return;
  String line = Serial.readStringUntil('\n');
  line.trim();
  if (!line.startsWith("PC,")) return;
  float v[5];
  int idx = 0, start = 3;
  for (int i = 3; i <= (int)line.length() && idx < 5; i++) {
    if (i == (int)line.length() || line[i] == ',') {
      v[idx++] = line.substring(start, i).toFloat();
      start = i + 1;
    }
  }
  if (idx == 5) {
    cpu = v[0]; gpu = v[1]; ram = v[2]; cpuT = v[3]; gpuT = v[4];
    lastSerialData = millis();
    if (screen == SCR_PC) drawPcBars();
  }
}

float drift(float v, float step, float lo, float hi) {
  v += random(-100, 101) / 100.0 * step;
  return constrain(v, lo, hi);
}

void simulatePc() {
  if (millis() - lastSerialData < 5000) return;   // tem dado real chegando
  cpu  = drift(cpu, 8, 3, 100);
  gpu  = drift(gpu, 6, 1, 100);
  ram  = drift(ram, 2, 30, 95);
  cpuT = drift(cpuT, 2, 38, 90);
  gpuT = drift(gpuT, 2, 35, 85);
}
