#include "../game/ov002_animation.h"

enum { DIE_SPRITE_EFFECT = 7 };

struct SoundEntry;
extern struct SoundEntry *Sound_PlayEffect(int sound, int slot, int value, int flags);

static inline int isDieShown(Ov002SpriteEffect *p, int i) {
    for (; i < SPRITE_EFFECT_SLOTS; i++, p++) {
        if (p->script && p->effectId == DIE_SPRITE_EFFECT) {
            return 1;
        }
    }
    return 0;
}

/* Hides the status panel, rolls the die and shows the panel again. Returns 0 at the end. */
int Ov002_UpdateDieRollEffect(Ov002Animation *self) {
    switch (self->step) {
    case 0:
        gOv002_DuelStatus.visible = 0;
        self->fadeOtherStatsOnDetailSide = 0;
        self->step = 1;
        self->timer = 0;
        break;
    case 1:
        if (self->timer < 15) {
            break;
        }
        Ov002_StartSpriteEffect(gOv002_SpriteEffects.slots, DIE_SPRITE_EFFECT, self->argument, 0, 0);
        self->step = 2;
        self->timer = 0;
        break;
    case 2: {
        Ov002SpriteEffect *p = gOv002_SpriteEffects.slots;
        int frame = self->timer;

        if (frame == 75 || frame == 90) {
            Sound_PlayEffect(0x3b, -1, 0, 1);
        } else if (frame == 155) {
            Sound_PlayEffect(0x4a, -1, 0, 1);
        }
        if (isDieShown(p, 0)) {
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
        self->fadeOtherStatsOnDetailSide = 1;
        self->recovery = EFFECT_RECOVERY_TICKS;
        self->mode = DUEL_EFFECT_NONE;
        return 0;
    }
    self->timer += 1;
    return 1;
}
