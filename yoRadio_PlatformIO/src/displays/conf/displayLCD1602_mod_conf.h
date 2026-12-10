/*************************************************************************************
    LCD1602_mod displays configuration file.
    More info on https://github.com/e2002/yoradio/wiki/Widgets#widgets-description
*************************************************************************************/

#ifndef displayLCD1602_mod_conf_h
#define displayLCD1602_mod_conf_h

#define DSP_WIDTH       16
#define TFT_FRAMEWDT    0
#define MAX_WIDTH       16
#define PLMITEMS        2

#define HIDE_IP
#define HIDE_TITLE2
#define HIDE_VOL
#define HIDE_VOLBAR
#define HIDE_HEAPBAR
#define HIDE_VU
#define HIDE_WEATHER
#define HIDE_DATE
#define META_MOVE

/* SROLLS  */                            /* {{ left, top, fontsize, align }, buffsize, uppercase, width, scrolldelay, scrolldelta, scrolltime } */
#define SDELTA      0 // 0 disables scrolling completely
#define STIME       400

// Combines station number + space + title into one string starting at x=0
const ScrollConfig    title1Conf   PROGMEM = {{ 0, 1, 1, WA_LEFT }, 140, true, 16, 2000, SDELTA, STIME };
const ScrollConfig  playlistConf   PROGMEM = {{ 1, 1, 1, WA_LEFT }, 140, true, 15, 2000, SDELTA, STIME };
const ScrollConfig      metaConf   PROGMEM = {{ 0, 1, 1, WA_LEFT }, 140, true, 16, 2000, SDELTA, STIME };

/* WIDGETS  */                           /* { left, top, fontsize, align } */
const WidgetConfig    bootstrConf  PROGMEM = { 0, 0, 1, WA_CENTER };
const WidgetConfig    bootWdtConf  PROGMEM = { 0, 1, 1, WA_CENTER };
const ProgressConfig  bootPrgConf  PROGMEM = { 250, 10, 4 };

// In the first row: clock HH:MM at 6th segment (index 5)
const WidgetConfig      clockConf  PROGMEM = { 5, 0, 1, WA_LEFT };

// RSSI indicator at 16th segment (index 15)
const WidgetConfig       rssiConf  PROGMEM = { 15, 0, 1, WA_LEFT };

// Fallback for volume dialog
const WidgetConfig        numConf  PROGMEM = { 0, 0, 1, WA_LEFT };

// Bitrate hidden or pushed out
const WidgetConfig    bitrateConf  PROGMEM = { 20, 0, 1, WA_RIGHT };

/* STRINGS  */
const char         numtxtFmt[]    PROGMEM = "%02d "; 
const char        bitrateFmt[]    PROGMEM = "";

/* MOVES  */                             /* { left, top, width } */
const MoveConfig   metaMove       PROGMEM = { 0, 1, 16 };

/* Missing stubs for display.cpp graphical logic */
const ScrollConfig weatherConf    PROGMEM = { { 0, 0, 1, WA_LEFT }, 140, true, MAX_WIDTH-6, 2000, 2, 400 };
const char         iptxtFmt[]     PROGMEM = "%s";

inline WidgetConfig getclockConf() { return clockConf; }
inline ScrollConfig getDateConf()  { return title1Conf; } 
inline MoveConfig getclockMove()   { return { 0, 0, -1 }; }
inline MoveConfig getdateMove()    { return metaMove; }

#endif
