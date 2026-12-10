#pragma once
#include <Adafruit_GFX.h>

#ifdef __cplusplus
extern "C" {
#endif

#ifdef DSP_LCD
  static inline uint8_t     clockfont_clamp_id(uint8_t id) { return 0; }
  static inline const GFXfont* clockfont_get(uint8_t id) { return nullptr; }
  static inline int8_t      clockfont_baseline(uint8_t id) { return 0; }
  static inline uint8_t     clockfont_advance(uint8_t id) { return 0; }
  static inline uint8_t     clockfont_count() { return 1; }
#else
  inline uint8_t     clockfont_clamp_id(uint8_t id);
  inline const GFXfont* clockfont_get(uint8_t id);
  inline int8_t      clockfont_baseline(uint8_t id);
  inline uint8_t     clockfont_advance(uint8_t id);
  inline uint8_t     clockfont_count();
#endif

#ifdef __cplusplus
}
#endif
