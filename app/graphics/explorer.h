#ifndef __explorer_h__
#define __explorer_h__

#ifdef __cplusplus
extern "C" {
#endif

#include "lvgl.h"

void explorer_style_init(void);
lv_obj_t *explorer_screen_create(void);

#ifdef __cplusplus
}
#endif
#endif /* __explorer_h__ */