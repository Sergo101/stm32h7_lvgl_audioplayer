#ifndef __main_screen_h__
#define __main_screen_h__

#ifdef __cplusplus
extern "C" {
#endif

#include "stdint.h"

void lv_example_get_started_button(void);
void slider_update(void);
void goto_screen(uint8_t scr_number);

#ifdef __cplusplus
}
#endif
#endif /* __main_screen_h__ */