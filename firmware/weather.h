#pragma once
// ============================================================
//  Clima
// ============================================================
void fetchWeather() {
  if (WiFi.status() != WL_CONNECTED) return;
  HTTPClient http;
  http.begin(WEATHER_URL);
  int code = http.GET();
  if (code == 200) {
    JsonDocument doc;
    if (!deserializeJson(doc, http.getString())) {
      wTemp = doc["current"]["temperature_2m"];
      wCode = doc["current"]["weather_code"];
      wMax  = doc["daily"]["temperature_2m_max"][0];
      wMin  = doc["daily"]["temperature_2m_min"][0];
      Serial.printf("Clima: %.1fC codigo %d\n", wTemp, wCode);
    }
  } else {
    Serial.printf("Erro clima: %d\n", code);
  }
  http.end();
  lastWeather = millis();
  if (screen == SCR_HOME) needRedraw = true;
}
