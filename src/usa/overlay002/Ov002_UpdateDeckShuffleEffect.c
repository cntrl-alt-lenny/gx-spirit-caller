#include "../game/ov002_animation.h"
#include <runtime/stdio.h>

extern char gOv002_SharedCardEffectPath[];
struct SoundEntry;
extern struct SoundEntry *Sound_PlayEffect(int sound, int slot, int value, int flags);

static inline int contains(Ov002SpriteEffect *p, int i) {
    for (; i < SPRITE_EFFECT_SLOTS; i++, p++) {
        if (p->script && p->effectId == 0x38) {
            return 1;
        }
    }
    return 0;
}

int Ov002_UpdateDeckShuffleEffect(Ov002Animation *self) {
    switch (self->step) {
    case 0:
        gOv002_DuelStatus.visible = 0;
        self->step = 1;
        self->timer = 0;
        break;
    case 1:
        if (self->timer < 15) {
            break;
        }
        Ov002_StartSpriteEffect(gOv002_SpriteEffects.slots, 0x38, self->selected.player, &self->position,
                0);
        sprintf(self->effects[0].path, gOv002_SharedCardEffectPath);
        self->step = 2;
        self->timer = 0;
        break;
    case 2: {
        Ov002SpriteEffect *p = gOv002_SpriteEffects.slots;
        int frame = self->timer;
        if (frame == 10 || frame == 25 || frame == 40) {
            Sound_PlayEffect(0x33, -1, 0, 1);
        }
        if (contains(p, 0)) {
            break;
        }
        self->step = 3;
        self->timer = 0;
        break;
    }
    case 3:
        if (self->timer < 15) {
            break;
        }
        self->step = 4;
        self->timer = 0;
        break;
    case 4:
        gOv002_DuelStatus.visible = 1;
        self->recovery = EFFECT_RECOVERY_TICKS;
        self->mode = DUEL_EFFECT_NONE;
        return 0;
    }
    self->timer += 1;
    return 1;
}
