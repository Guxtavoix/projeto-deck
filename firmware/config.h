#pragma once
// ============================================================
//  Display de Mesa - prototipo no Wokwi (Fase 1 + teclas)
//  ESP32-S3 + ILI9341 (substitui a ST77922 da placa real)
//  6 teclas (atalhos) + encoder (volume/telas) + LED RGB
// ============================================================
#include <WiFi.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>
#include <SPI.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ILI9341.h>
#include "time.h"
#include <AnimatedGIF.h>
#include "gif_data.h"

// ---------- Pinos ----------
#define TFT_CS   10
#define TFT_DC    9
#define TFT_RST   8      // SPI padrao do S3: MOSI 11, SCK 12, MISO 13

const int KEY_PINS[6] = {4, 5, 6, 7, 15, 16};
#define ENC_CLK  17
#define ENC_DT   18
#define ENC_SW   21

#define LED_R    38
#define LED_G    39
#define LED_B    40

// ---------- Config ----------
const char* WIFI_SSID = "Wokwi-GUEST";   // rede simulada do Wokwi
const char* WIFI_PASS = "";
const char* WEATHER_URL =
  "http://api.open-meteo.com/v1/forecast?latitude=-24.96&longitude=-53.46"
  "&current=temperature_2m,weather_code"
  "&daily=temperature_2m_max,temperature_2m_min"
  "&timezone=America%2FSao_Paulo&forecast_days=1";

// ---------- Cores (RGB565) ----------
#define C_BG      0x0841
#define C_CARD    0x18E3
#define C_LINE    0x31A6
#define C_TEXT    0xFFFF
#define C_MUTED   0x8C71
#define C_BLUE    0x3D7F
#define C_ORANGE  0xFC60
#define C_GREEN   0x2EAA
#define C_RED     0xF8A6
#define C_YELLOW  0xFEA0
#define C_NIGHT   0x0863   // fundo do GIF de descanso

Adafruit_ILI9341 tft(TFT_CS, TFT_DC, TFT_RST);
void setLed(int r, int g, int b);
