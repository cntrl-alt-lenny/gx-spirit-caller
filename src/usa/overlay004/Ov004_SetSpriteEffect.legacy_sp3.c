#include "ov004_wifi.h"

/* Effects that use a matrix. */
#define EFFECT_AFFINE 0x100
#define EFFECT_AFFINE_DOUBLE 0x300
#define AFFINE_SHIFT 25

static inline void SetEffect(UiOam *oam, int effect, int affine) {
    if (effect != EFFECT_AFFINE && effect != EFFECT_AFFINE_DOUBLE) {
        oam->attr01 = (oam->attr01 & ~UI_OAM_MODE_MASK) | effect;
    } else {
        oam->attr01 = (oam->attr01 & ~UI_OAM_MODE_MASK) | effect | (affine << AFFINE_SHIFT);
    }
}

/* Shows, hides, turns or scales one entry or the whole sprite. `affine` is the number of the
 * matrix. */
void Ov004_SetSpriteEffect(UiSprite *sprite, int index, int effect, int affine) {
    UiOam *entries = sprite->oam;

    if (index >= 0) {
        SetEffect(&entries[index], effect, affine);
    } else {
        for (index = 0; index < sprite->count; index++) {
            SetEffect(&entries[index], effect, affine);
        }
    }
}
