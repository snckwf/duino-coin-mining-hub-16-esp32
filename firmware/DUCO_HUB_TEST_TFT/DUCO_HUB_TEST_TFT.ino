// Prova al banco del TFT 2,01" 240x296 JD9853 per l'hub DuinoCoin, in ORIZZONTALE.
// Collegamenti: GND-GND, VCC-3V3, SCL-D18, SDA-D23, RST-D17, DC-D16, CS-D5, BL-D4
// Il bordo bianco deve vedersi intero e i colori devono essere quelli scritti.
// Alterna le rotazioni 1 e 3: annotare quella che si legge dritta.
#define LGFX_USE_V1
#include <LovyanGFX.hpp>

class LGFX : public lgfx::LGFX_Device {
  lgfx::Panel_JD9853 _panel;
  lgfx::Bus_SPI _bus;
  lgfx::Light_PWM _light;

public:
  LGFX() {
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
    p.invert = true;
    p.rgb_order = false;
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

LGFX tft;

void setup() {
  tft.init();
  tft.setBrightness(200);
}

void loop() {
  static uint8_t r = 1;
  tft.setRotation(r);
  tft.fillScreen(TFT_BLACK);
  // Angoli arrotondati: raggio 8,2 mm = circa 61 pixel
  tft.drawRoundRect(0, 0, tft.width(), tft.height(), 61, TFT_WHITE);
  const uint16_t c[3] = {TFT_RED, TFT_GREEN, TFT_BLUE};
  const char *n[3] = {"ROSSO", "VERDE", "BLU"};
  tft.setTextColor(TFT_WHITE);
  tft.setTextDatum(lgfx::textdatum_t::top_center);
  tft.drawString("Rotazione " + String(r), tft.width() / 2, 28, &fonts::Font4);
  tft.setTextDatum(lgfx::textdatum_t::middle_left);
  for (int i = 0; i < 3; i++) {
    tft.fillRect(60, 75 + i * 45, 70, 34, c[i]);
    tft.drawString(n[i], 145, 92 + i * 45, &fonts::Font4);
  }
  r = (r == 1) ? 3 : 1;
  delay(4000);
}
