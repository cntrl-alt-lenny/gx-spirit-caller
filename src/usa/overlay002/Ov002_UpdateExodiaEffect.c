#include "../game/ov002_animation.h"
#include <runtime/stdio.h>

extern int data_ov002_022ccb54[];
extern char data_ov002_022ccee4[];
extern int Sound_PlayEffect(int sound, int slot, int value, int flags);
extern int Sound_SetVolume(int modeArg, void *arg1, void *arg2);

static inline int contains(int i, Ov002SpriteEffect *p) {
    for (; i < SPRITE_EFFECT_SLOTS; i++, p++) {
        if (p->script && p->effectId == 0x15) {
            return 1;
        }
    }
    return 0;
}

int Ov002_UpdateExodiaEffect(Ov002Animation *self) {
    switch (self->step) {
    case 0:
        data_ov002_022d1a18.visible = 0;
        self->step = 1;
        self->timer = 0;
        break;
    case 1:
        if (self->timer == 8) {
            Sound_SetVolume(data_ov002_022d0e4c.music, 0, 30);
        }
        if (self->timer == 39) {
            Sound_PlayEffect(0x2d, -1, 0, 1);
        }
        if (self->timer >= 45) {
            int i;
            char *dest;
            Ov002_StartSpriteEffect(data_ov002_022d281c, 0x15, 0, 0, 0);
            dest = (char *)self->effects;
            for (i = 0; i < 5; i++, dest += sizeof(Ov002Picture)) {
                sprintf(dest, data_ov002_022ccee4, data_ov002_022ccb54[i]);
            }
            self->step = 2;
            self->timer = 0;
        }
        break;
    case 2: {
        Ov002SpriteEffect *p = data_ov002_022d281c;
        if (self->timer == 55 || self->timer == 70 || self->timer == 85 || self->timer == 100 ||
                self->timer == 115) {
            Sound_PlayEffect(0x52, -1, 0, 1);
        }
        if (self->timer == 190) {
            Sound_PlayEffect(0x50, -1, 0, 1);
        }
        if (contains(0, p)) {
            break;
        }
        Ov002_StartSpriteEffect(p, 0x16, 0, 0, 0);
        self->step = 3;
        self->timer = 0;
        break;
    }
    case 3:
        if (self->timer == 225) {
            Sound_PlayEffect(0x51, -1, 0, 1);
        }
        if (self->timer >= 300) {
            self->step = 4;
            self->timer = 0;
        }
        break;
    case 4:
        if (self->timer >= 15) {
            self->step = 5;
            self->timer = 0;
        }
        break;
    case 5:
        data_ov002_022d1a18.visible = 1;
        self->recovery = EFFECT_RECOVERY_TICKS;
        self->mode = DUEL_EFFECT_NONE;
        return 0;
    }
    self->timer += 1;
    return 1;
}
