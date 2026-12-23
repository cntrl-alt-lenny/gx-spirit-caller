#include "ov004_wifi.h"

#define FADE_REVERSED 0x01      /* towards the normal picture */
#define FADE_DARK 0x10          /* black instead of white */

typedef struct {
    u8 flags[UI_FADE_KINDS];
} UiFadeFlags;

extern const UiFadeFlags data_ov004_02209a3c;
extern const UiFadeLevels data_ov004_02209a38;      /* brightness at the end */

extern int func_0208bde0(int dividend, int divisor);

/* Advances a fade by one frame, and ends it. */
void func_ov004_021feb0c(UiTask *task, void *arg) {
    UiFade *fade = arg;
    UiFadeFlags flags = data_ov004_02209a3c;
    UiFadeLevels ends = data_ov004_02209a38;
    int level;

    fade->frame++;
    level = func_0208bde0(fade->frame * UI_BRIGHTNESS_MAX, fade->frames);
    if (flags.flags[fade->kind] & FADE_REVERSED) {
        level = UI_BRIGHTNESS_MAX - level;
    }
    if (flags.flags[fade->kind] & FADE_DARK) {
        level = -level;
    }
    if (fade == &data_ov004_02293c80->fades[0]) {
        func_0208e254(UI_REG_BLDCNT_SUB, level);
    } else {
        func_0208e254(UI_REG_BLDCNT, level);
    }
    if (fade->frame >= fade->frames) {
        if (fade == &data_ov004_02293c80->fades[0]) {
            func_0208e254(UI_REG_BLDCNT_SUB, ends.level[fade->kind]);
        } else {
            func_0208e254(UI_REG_BLDCNT, ends.level[fade->kind]);
        }
        fade->running = FALSE;
        func_ov004_02200aac(1, task);
    }
}
