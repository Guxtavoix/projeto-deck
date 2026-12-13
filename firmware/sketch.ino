// ============================================================
//  Projeto Deck - display de mesa com ESP32-S3
//  Arquivo principal: so junta os modulos e roda setup/loop.
//  Cada modulo (.h) cuida de uma parte do sistema.
// ============================================================
#include "config.h"
#include "state.h"
#include "ui_common.h"
#include "screen_home.h"
#include "screen_pc.h"
#include "screen_deck.h"
#include "overlays.h"
#include "screen_gif.h"
#include "render.h"
#include "led.h"
#include "weather.h"
#include "pc_link.h"
#include "input.h"

// ============================================================
//  Setup / Loop
// ============================================================
void setup() {
  Serial.begin(115200);
  for (int i = 0; i < 6; i++) { pinMode(KEY_PINS[i], INPUT_PULLUP); keyLast[i] = HIGH; }
  pinMode(ENC_CLK, INPUT_PULLUP);
  pinMode(ENC_DT, INPUT_PULLUP);
  pinMode(ENC_SW, INPUT_PULLUP);
  encLastClk = digitalRead(ENC_CLK);
  pinMode(LED_R, OUTPUT); pinMode(LED_G, OUTPUT); pinMode(LED_B, OUTPUT);

  tft.begin();
  tft.setRotation(1);           // se aparecer de cabeca pra baixo, troque pra 3
  tft.fillScreen(C_BG);
  centerText("Display de Mesa", 160, 90, 2, C_TEXT);
  centerText("Conectando no Wi-Fi...", 160, 120, 1, C_MUTED);

  WiFi.begin(WIFI_SSID, WIFI_PASS, 6);
  unsigned long t0 = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - t0 < 15000) delay(200);
  Serial.println(WiFi.status() == WL_CONNECTED ? "WiFi conectado" : "WiFi falhou");

  configTime(-3 * 3600, 0, "pool.ntp.org", "time.google.com");
  gif.begin(LITTLE_ENDIAN_PIXELS);
  fetchWeather();
  lastInput = millis();
  redrawAll();
}

void loop() {
  readKeys();
  readEncoder();
  readSerial();

  unsigned long now = millis();

  if (now - lastWeather > 15UL * 60 * 1000) fetchWeather();

  if (now - lastPcUpdate > 1000) {
    lastPcUpdate = now;
    simulatePc();
    updateStatusLed();
    if (screen == SCR_PC && volUntil == 0) drawPcBars();
  }

  // descanso automatico depois de IDLE_MS sem mexer
  if (screen != SCR_GIF && now - lastInput > IDLE_MS) {
    wakeScreen = screen;
    screen = SCR_GIF;
    toastUntil = 0; volUntil = 0;
    needRedraw = true;
  }
  if (screen == SCR_GIF && !needRedraw) { updateGif(); delay(2); return; }

  // fim dos overlays: redesenha o que ficou por baixo
  if (toastUntil && now > toastUntil) { toastUntil = 0; drawHeader(); }
  if (volUntil && now > volUntil)     { volUntil = 0; needRedraw = true; }

  if (needRedraw) redrawAll();
  else if (screen == SCR_HOME) drawHomeTime(false);

  delay(5);
}
