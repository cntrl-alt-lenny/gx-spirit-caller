#include "../game/ov002_animation.h"
#include <runtime/stdio.h>

extern char data_ov002_022ccee4[];
extern char data_ov002_022ccef8[];
extern int Sound_PlayEffect(int sound, int slot, int value, int flags);

static inline int contains(Ov002SpriteEffect *p, int i) {
    for (; i < SPRITE_EFFECT_SLOTS; i++, p++) {
        if (p->script && p->effectId == 0x33) {
            return 1;
        }
    }
    return 0;
}

int Ov002_UpdateDestructionEffect(Ov002Animation *self) {
    switch (self->step) {
    case 0:
        Ov002_StartSpriteEffect(data_ov002_022d281c, 0x33, 0, &self->position, 0);
        sprintf(self->effects[0].path, data_ov002_022ccee4, self->cardId);
        sprintf(self->effects[1].path, data_ov002_022ccef8);
        data_ov002_022d1a18.visible = 0;
        self->step = 1;
        self->timer = 0;
        break;
    case 1: {
        Ov002SpriteEffect *p = data_ov002_022d281c;
        if (self->timer == 15) {
            Sound_PlayEffect(0x34, -1, 0, 1);
        }
        if (contains(p, 0)) {
            break;
        }
        self->step = 2;
        self->timer = 0;
        break;
    }
    case 2:
        data_ov002_022d1a18.visible = 1;
        self->recovery = EFFECT_RECOVERY_TICKS;
        self->hideCardTicks = 3;
        self->mode = DUEL_EFFECT_NONE;
        return 0;
    }
    self->timer += 1;
    return 1;
}
