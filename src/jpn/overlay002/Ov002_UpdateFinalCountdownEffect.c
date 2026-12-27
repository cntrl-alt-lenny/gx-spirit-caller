#include "../game/ov002_animation.h"

extern int Sound_PlayEffect(int sound, int slot, int value, int flags);

static inline int contains(int i, Ov002SpriteEffect *p) {
    for (; i < SPRITE_EFFECT_SLOTS; i++, p++) {
        if (p->script && p->effectId == 0x1a) {
            return 1;
        }
    }
    return 0;
}

int Ov002_UpdateFinalCountdownEffect(Ov002Animation *self) {
    switch (self->step) {
    case 0:
        data_ov002_022d1a18.visible = 0;
        self->step = 1;
        self->timer = 0;
        break;
    case 1:
        if (self->timer >= 45) {
            Ov002_StartSpriteEffect(data_ov002_022d281c, 0x1a, self->argument, 0, 0);
            self->step = 2;
            self->timer = 0;
        }
        break;
    case 2: {
        Ov002SpriteEffect *p;
        int elapsed = self->timer - 30;
        int turnIndex = elapsed / 9;
        p = data_ov002_022d281c;
        if (elapsed % 9 == 0 && turnIndex >= 0 && turnIndex < 20) {
            Sound_PlayEffect(0x5a, -1, 0, 1);
        }
        if (self->timer == 228) {
            Sound_PlayEffect(0x5b, -1, 0, 1);
        }
        if (contains(0, p)) {
            break;
        }
        self->step = 3;
        self->timer = 0;
        break;
    }
    case 3:
        if (self->timer >= 15) {
            self->step = 4;
            self->timer = 0;
        }
        break;
    case 4:
        data_ov002_022d1a18.visible = 1;
        self->recovery = EFFECT_RECOVERY_TICKS;
        self->mode = DUEL_EFFECT_NONE;
        return 0;
    }
    self->timer += 1;
    return 1;
}
