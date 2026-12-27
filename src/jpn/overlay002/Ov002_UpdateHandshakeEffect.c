#include "../game/ov002_animation.h"


static inline int contains(int i) {
    Ov002SpriteEffect *p = data_ov002_022d281c;

    for (; i < SPRITE_EFFECT_SLOTS; i++, p++) {
        if (p->script && p->effectId == 0x19) {
            return 1;
        }
    }
    return 0;
}

int Ov002_UpdateHandshakeEffect(Ov002Animation *self) {
    switch (self->step) {
    case 0:
        data_ov002_022d1a18.visible = 0;
        self->step = 1;
        self->timer = 0;
        break;
    case 1:
        if (self->timer < 15) {
            break;
        }
        Ov002_StartSpriteEffect(data_ov002_022d281c, 0x19, self->argument, 0, 0);
        self->step = 2;
        self->timer = 0;
        break;
    case 2:
        if (contains(0)) {
            break;
        }
        self->step = 3;
        self->timer = 0;
        break;
    case 3:
        if (self->timer < 15) {
            break;
        }
        self->step = 4;
        self->timer = 0;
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
