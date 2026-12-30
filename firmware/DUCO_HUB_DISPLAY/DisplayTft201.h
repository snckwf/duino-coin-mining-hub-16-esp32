// Schermata per TFT 2,01" 240x296 SPI con controller JD9853 (scheda 16 dell'hub).
// Montaggio in ORIZZONTALE, pin a sinistra. Sostituisce DisplayHal.h quando in Settings.h
// e' attivo DISPLAY_JD9853. Non tocca il codice di mining. Richiede la libreria LovyanGFX.
// Il saldo arriva dall'API pubblica https://server.duinocoin.com/balances/<utente>
//
// Collegamenti: GND-GND, VCC-3V3, SCL-D18, SDA-D23, RST-D17, DC-D16, CS-D5, BL-D4
#ifndef DISPLAY_TFT201_H
#define DISPLAY_TFT201_H

#define LGFX_USE_V1
#include <LovyanGFX.hpp>
#include <esp_timer.h>

// 1 = orizzontale; 3 = orizzontale capovolto di 180 gradi
#define TFT201_ROTAZIONE 1
#define TFT201_LUMINOSITA 180
// Se i colori appaiono in negativo mettere false; se rosso e blu sono scambiati mettere true
#define TFT201_INVERTI true
#define TFT201_ORDINE_RGB false
// Ogni quanto rileggere il saldo del wallet
#define SALDO_MINUTI 10

class LGFX_Hub : public lgfx::LGFX_Device {
  lgfx::Panel_JD9853 _panel;
  lgfx::Bus_SPI _bus;
  lgfx::Light_PWM _light;

public:
  LGFX_Hub() {
    auto b = _bus.config();
    b.spi_host = SPI3_HOST;
    b.spi_mode = 0;
    b.freq_write = 27000000;
    b.pin_sclk = 18;
    b.pin_mosi = 23;
    b.pin_miso = -1;
    b.pin_dc = 16;
    _bus.config(b);
    _panel.setBus(&_bus);

    auto p = _panel.config();
    p.pin_cs = 5;
    p.pin_rst = 17;
    p.pin_busy = -1;
    p.memory_width = 240;
    p.memory_height = 320;
    p.panel_width = 240;
    p.panel_height = 296;
    p.offset_x = 0;
    p.offset_y = 0;
    p.readable = false;
    p.invert = TFT201_INVERTI;
    p.rgb_order = TFT201_ORDINE_RGB;
    _panel.config(p);

    auto l = _light.config();
    l.pin_bl = 4;
    l.freq = 5000;
    l.pwm_channel = 7;
    _light.config(l);
    _panel.setLight(&_light);
    setPanel(&_panel);
  }
};

static LGFX_Hub tft;
static SemaphoreHandle_t tft_mutex = NULL;
static bool tft_griglia = false;

static const uint16_t COL_ORO = 0xFD20;
static const uint16_t COL_GRIGIO = 0x9CD3;
static const uint16_t COL_LINEA = 0x39E7;
static const int CX = 148;  // centro dello schermo in orizzontale

static double saldo = -1;            // -1 = non ancora letto (protetto da tft_mutex)
static uint32_t saldo_letto_ms = 0;  // ultima lettura riuscita

// Scrive un testo cancellando prima la sua fascia (larghezza in pixel)
static void tft_scrivi(const String &testo, int x, int y, int larghezza, const lgfx::IFont *font,
                       uint16_t colore, lgfx::textdatum_t allinea) {
  tft.setTextDatum(allinea);
  tft.setTextPadding(larghezza);
  tft.setTextColor(colore, TFT_BLACK);
  tft.drawString(testo, x, y, font);
  tft.setTextPadding(0);
}

static void tft_centro(const String &testo, int y, int larghezza, const lgfx::IFont *font, uint16_t colore) {
  tft_scrivi(testo, CX, y, larghezza, font, colore, lgfx::textdatum_t::top_center);
}

static void tft_sinistra(const String &testo, int x, int y, int larghezza, const lgfx::IFont *font, uint16_t colore) {
  tft_scrivi(testo, x, y, larghezza, font, colore, lgfx::textdatum_t::top_left);
}

static void tft_testata() {
  tft.fillScreen(TFT_BLACK);
  tft_centro("DuinoCoin", 10, 0, &fonts::Font4, COL_ORO);
  tft.drawFastHLine(12, 39, 272, COL_LINEA);
}

static void tft_segnale() {
  int rssi = WiFi.RSSI();
  int tacche = (rssi > -50) ? 4 : (rssi > -60) ? 3 : (rssi > -75) ? 2 : 1;
  for (int i = 0; i < 4; i++) {
    int h = 5 + i * 4;
    tft.fillRect(228 + i * 9, 33 - h, 7, h, i < tacche ? TFT_GREEN : COL_LINEA);
  }
}

// Legge il saldo dall'API ufficiale. Restituisce -1 se qualcosa non va.
static double saldo_scarica() {
  double valore = -1;
  WiFiClientSecure client;
  HTTPClient https;
  client.setInsecure();
  https.setTimeout(10000);
  if (!https.begin(client, "https://server.duinocoin.com/balances/" + String(DUCO_USER))) return -1;
  if (https.GET() == HTTP_CODE_OK) {
    JsonDocument doc;
    if (!deserializeJson(doc, https.getString()) && doc["success"].as<bool>() &&
        doc["result"]["balance"].is<double>()) {
      valore = doc["result"]["balance"].as<double>();
    }
  }
  https.end();
  return valore;
}

static void saldo_task(void *) {
  while (WiFi.status() != WL_CONNECTED) delay(1000);
  delay(15000);  // prima lascia partire il mining
  for (;;) {
    double v = (WiFi.status() == WL_CONNECTED) ? saldo_scarica() : -1;
    if (v >= 0) {
      xSemaphoreTake(tft_mutex, portMAX_DELAY);
      saldo = v;
      saldo_letto_ms = millis();
      xSemaphoreGive(tft_mutex);
    }
    // Se la lettura fallisce riprova dopo 2 minuti e resta l'ultimo valore
    delay((v >= 0 ? SALDO_MINUTI : 2) * 60000UL);
  }
}

void screen_setup() {
  tft_mutex = xSemaphoreCreateMutex();
  tft.init();
  tft.setRotation(TFT201_ROTAZIONE);
  tft.setBrightness(TFT201_LUMINOSITA);
  tft.fillScreen(TFT_BLACK);
  xTaskCreatePinnedToCore(saldo_task, "saldo", 12288, NULL, 1, NULL, 1);
}

void display_boot() {
  tft_testata();
  tft_centro("Firmware ufficiale", 65, 0, &fonts::Font2, COL_GRIGIO);
  tft_centro(String(SOFTWARE_VERSION), 85, 0, &fonts::Font4, TFT_WHITE);
  tft_centro("Compilato", 135, 0, &fonts::Font2, COL_GRIGIO);
  tft_centro(String(__DATE__), 155, 0, &fonts::Font4, TFT_WHITE);
  tft_griglia = false;
}

void display_info(String message) {
  if (!tft_mutex || xSemaphoreTake(tft_mutex, pdMS_TO_TICKS(500)) != pdTRUE) return;
  tft_testata();
  tft_centro(String(RIG_IDENTIFIER), 85, 0, &fonts::Font4, TFT_WHITE);
  tft_centro(message, 135, 0, &fonts::Font2, COL_GRIGIO);
  tft_griglia = false;
  xSemaphoreGive(tft_mutex);
}

void display_mining_results(String hashrate, String accepted_shares, String total_shares, String uptime, String node,
                            String difficulty, String sharerate, String ping, String accept_rate) {
  // Chiamata dai due core: chi trova lo schermo occupato salta il giro
  static uint32_t ultimo = 0;
  if (!tft_mutex || xSemaphoreTake(tft_mutex, 0) != pdTRUE) return;
  if (tft_griglia && millis() - ultimo < 1000) {
    xSemaphoreGive(tft_mutex);
    return;
  }
  ultimo = millis();

  if (!tft_griglia) {
    tft_testata();
    tft_sinistra("Saldo wallet (DUCO)", 12, 43, 0, &fonts::Font2, COL_GRIGIO);
    tft_sinistra("kH/s", 176, 151, 0, &fonts::Font2, COL_GRIGIO);
    tft_scrivi("Acceso da", 284, 122, 0, &fonts::Font2, COL_GRIGIO, lgfx::textdatum_t::top_right);
    tft_sinistra("Accettate", 20, 181, 0, &fonts::Font2, COL_GRIGIO);
    tft_sinistra("Resa", 126, 181, 0, &fonts::Font2, COL_GRIGIO);
    tft_sinistra("Ping ms", 220, 181, 0, &fonts::Font2, COL_GRIGIO);
    tft.drawFastHLine(12, 114, 272, COL_LINEA);
    tft.drawFastHLine(12, 175, 272, COL_LINEA);
    tft_griglia = true;
  }

  // Tempo di accensione anche oltre le 24 ore
  uint32_t s = esp_timer_get_time() / 1000000ULL;
  char acceso[24];
  snprintf(acceso, sizeof(acceso), "%lug %02lu:%02lu", (unsigned long)(s / 86400),
           (unsigned long)(s / 3600 % 24), (unsigned long)(s / 60 % 60));

  // Il saldo diventa grigio se non si aggiorna da piu' di un'ora
  char testo_saldo[24] = "----";
  if (saldo >= 0) snprintf(testo_saldo, sizeof(testo_saldo), saldo < 1000000 ? "%.2f" : "%.0f", saldo);
  bool fresco = saldo >= 0 && millis() - saldo_letto_ms < 3600000UL;

  tft_segnale();
  tft_centro(testo_saldo, 61, 272, &fonts::Font7, fresco ? COL_ORO : COL_GRIGIO);
  tft_sinistra(hashrate, 12, 121, 158, &fonts::Font7, TFT_GREEN);
  tft_scrivi(acceso, 284, 140, 80, &fonts::Font2, TFT_WHITE, lgfx::textdatum_t::top_right);
  tft_sinistra(accepted_shares, 20, 198, 110, &fonts::Font4, TFT_WHITE);
  tft_sinistra(accept_rate + "%", 126, 198, 90, &fonts::Font4, TFT_WHITE);
  tft_sinistra(ping, 220, 198, 58, &fonts::Font4, TFT_WHITE);

  xSemaphoreGive(tft_mutex);
}

#endif
