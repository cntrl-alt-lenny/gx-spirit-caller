#include "ov004_wifi.h"

#define FADE_REVERSED 0x01      /* towards the normal picture */
#define FADE_DARK 0x10          /* black instead of white */

typedef struct {
    u8 flags[UI_FADE_KINDS];
} UiFadeFlags;

extern const UiFadeFlags gOv004_FadeFlags;
extern const UiFadeLevels gOv004_FadeEndLevels;

extern int FX_DivS32(int numer, int denom);

/* Advances a fade by one frame, and ends it. */
void Ov004_UpdateFade(UiTask *task, void *arg) {
    UiFade *fade = arg;
    UiFadeFlags flags = gOv004_FadeFlags;
    UiFadeLevels ends = gOv004_FadeEndLevels;
    int level;

    fade->frame++;
    level = FX_DivS32(fade->frame * UI_BRIGHTNESS_MAX, fade->frames);
    if (flags.flags[fade->kind] & FADE_REVERSED) {
        level = UI_BRIGHTNESS_MAX - level;
    }
    if (flags.flags[fade->kind] & FADE_DARK) {
        level = -level;
    }
    if (fade == &gOv004_Fades->fades[0]) {
        Blend_UpdateBrightness(&REG_DB_BLDCNT, level);
    } else {
        Blend_UpdateBrightness(&REG_BLDCNT, level);
    }
    if (fade->frame >= fade->frames) {
        if (fade == &gOv004_Fades->fades[0]) {
            Blend_UpdateBrightness(&REG_DB_BLDCNT, ends.level[fade->kind]);
        } else {
            Blend_UpdateBrightness(&REG_BLDCNT, ends.level[fade->kind]);
        }
        fade->running = FALSE;
        Ov004_RemoveTask(UI_TASKS_VBLANK, task);
    }
}
