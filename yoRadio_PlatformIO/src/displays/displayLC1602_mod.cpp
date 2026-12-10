#include "../core/options.h"
#if DSP_MODEL==DSP_1602I2C_MOD || DSP_MODEL==DSP_1602_MOD
#include "dspcore.h"
#include <WiFi.h>
#include "../core/config.h"

#ifndef SCREEN_ADDRESS
  #define SCREEN_ADDRESS 0x27
#endif

DspCore::DspCore(): DSP_INIT {}

void DspCore::apScreen() {
  clear();
  setCursor(0,0);
  print(const_lcdApMode);
  setCursor(0,1);
  print(config.ipToStr(WiFi.softAPIP()));
}

void DspCore::initDisplay() {
#ifdef LCD_I2C
  init();
  backlight();
#else
  begin(16, 2);
#endif
  clearClipping();

  // Create custom characters for RSSI stairs (1 to 5)
  uint8_t rssi1[8] = {0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x10};
  uint8_t rssi2[8] = {0x00,0x00,0x00,0x00,0x00,0x00,0x08,0x0C};
  uint8_t rssi3[8] = {0x00,0x00,0x00,0x00,0x00,0x04,0x0C,0x1C};
  uint8_t rssi4[8] = {0x00,0x00,0x00,0x00,0x02,0x06,0x0E,0x1E};
  uint8_t rssi5[8] = {0x00,0x00,0x00,0x01,0x03,0x07,0x0F,0x1F};

  createChar(1, rssi1);
  createChar(2, rssi2);
  createChar(3, rssi3);
  createChar(4, rssi4);
  createChar(5, rssi5);
}

void DspCore::fillRect(int16_t x, int16_t y, int16_t w, int16_t h, uint16_t color){
  if(w<2) return;
  char buf[width()+1] = { 0 };
  snprintf(buf, sizeof(buf), "%*s%s", w-1, "", " ");
  setCursor(x, y);
  print(buf);
  setCursor(x, y);
}

uint16_t DspCore::width(){ return 16; }

uint16_t DspCore::height(){ return 2; }

void DspCore::clearDsp(bool black){ clear(); }
void DspCore::flip(){ }
void DspCore::invert(){ }
void DspCore::sleep(void) { 
  noDisplay();
#ifdef LCD_I2C
  noBacklight();
#endif
}
void DspCore::wake(void) { 
  display();
#ifdef LCD_I2C
  backlight();
#endif
}

#endif
