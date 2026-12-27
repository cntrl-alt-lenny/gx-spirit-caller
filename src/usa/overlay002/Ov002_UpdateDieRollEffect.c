#include "../game/ov002_animation.h"

extern int Sound_PlayEffect(int sound, int slot, int value, int flags);

static inline int contains(Ov002SpriteEffect *p, int i) {
    for (; i < SPRITE_EFFECT_SLOTS; i++, p++) {
        if (p->script && p->effectId == 7) {
            return 1;
        }
    }
    return 0;
}

int Ov002_UpdateDieRollEffect(Ov002Animation *self) {
    switch (self->step) {
    case 0:
        data_ov002_022d1a18.visible = 0;
        self->unkC48 = 0;
        self->step = 1;
        self->timer = 0;
        break;
    case 1:
        if (self->timer < 15) {
            break;
        }
        Ov002_StartSpriteEffect(data_ov002_022d281c, 7, self->argument, 0, 0);
        self->step = 2;
        self->timer = 0;
        break;
    case 2: {
        Ov002SpriteEffect *p = data_ov002_022d281c;
        int frame = self->timer;
        if (frame == 75 || frame == 90) {
            Sound_PlayEffect(0x3b, -1, 0, 1);
        } else if (frame == 155) {
            Sound_PlayEffect(0x4a, -1, 0, 1);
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
        data_ov002_022d1a18.visible = 1;
        self->unkC48 = 1;
        self->recovery = EFFECT_RECOVERY_TICKS;
        self->mode = DUEL_EFFECT_NONE;
        return 0;
    }
    self->timer += 1;
    return 1;
}
