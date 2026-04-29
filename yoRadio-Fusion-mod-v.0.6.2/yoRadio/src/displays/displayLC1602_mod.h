#ifndef displayLC1602_mod_h
#define displayLC1602_mod_h

#include "Arduino.h"

#define DSP_NOT_FLIPPED

// Support only 1602 MOD here, but we can do 2004 check if needed
#if DSP_MODEL==DSP_1602I2C_MOD
  #define LCD_I2C
  #include "../LiquidCrystalI2C/LiquidCrystalI2CEx.h"
#else
  #include <LiquidCrystal.h>
#endif

#ifdef LCD_I2C
  typedef LiquidCrystal_I2C yoDisplay;
  #define DSP_INIT LiquidCrystal_I2C(SCREEN_ADDRESS, 16, 2, I2C_SDA, I2C_SCL)
#else
  typedef LiquidCrystal yoDisplay;
  #define DSP_INIT LiquidCrystal(LCD_RS, LCD_E, LCD_D4, LCD_D5, LCD_D6, LCD_D7)
#endif

#include "tools/commongfx.h"

// Always use the mod conf
#include "conf/displayLCD1602_mod_conf.h"

#define BOOT_PRG_COLOR    0x1
#define BOOT_TXT_COLOR    0x1
#define PINK              0x1

/* not used required */
#define bootLogoTop     0
const char           rssiFmt[]    PROGMEM = "";
const MoveConfig    clockMove     PROGMEM = { 0, 0, -1 };
const MoveConfig   weatherMove    PROGMEM = { 0, 0, -1 };
const MoveConfig   weatherMoveVU    PROGMEM = { 0, 0, -1 };
const char  const_lcdApMode[]    PROGMEM = "YORADIO AP MODE";
const char  const_lcdApName[]    PROGMEM = "AP NAME: ";
const char  const_lcdApPass[]    PROGMEM = "PASSWORD: ";

#endif
