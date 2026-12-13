#pragma once
// ---------- Estado ----------
enum Screen { SCR_HOME, SCR_PC, SCR_DECK, SCR_GIF, SCR_COUNT };
int screen = SCR_HOME;
bool needRedraw = true;

// Clima
float wTemp = NAN, wMax = NAN, wMin = NAN;
int   wCode = -1;
unsigned long lastWeather = 0;

// PC (simulado; pode receber dados reais pela serial)
float cpu = 35, gpu = 20, ram = 55, cpuT = 52, gpuT = 45;
unsigned long lastPcUpdate = 0, lastSerialData = 0;
const char* songs[][2] = {
  {"After Hours", "The Weeknd"},
  {"Blinding Lights", "The Weeknd"},
  {"Do I Wanna Know?", "Arctic Monkeys"},
};
int song = 0;
bool playing = true;

// Teclas
const char* KEY_NAMES[6] = {"Mute mic", "Play/Pause", "Proxima", "Pasta", "Print", "Bloquear"};
const uint16_t KEY_COLORS[6] = {C_RED, C_GREEN, C_BLUE, C_YELLOW, C_ORANGE, C_MUTED};
bool keyLast[6];
unsigned long keyTime[6];
int activeKey = -1;

// Encoder
int volume = 50;
bool muted = false;
int encLastClk;
bool swLast = HIGH;
unsigned long swDownAt = 0;

// Overlays
unsigned long toastUntil = 0, volUntil = 0;
String toastText;
int lastMinute = -1, lastSecond = -1;

// Descanso (GIF)
AnimatedGIF gif;
const unsigned long IDLE_MS = 30000;   // 30s sem mexer -> descanso
unsigned long lastInput = 0, nextGifFrame = 0;
int wakeScreen = SCR_HOME;
int gifX = 0, gifY = 0, gifMinute = -1;
