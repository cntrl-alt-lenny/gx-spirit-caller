#include "../game/ov002_animation.h"
#include <runtime/stdio.h>

extern char data_ov002_022ccee4[];
extern int Sound_PlayEffect(int sound, int slot, int value, int flags);
extern void *Ov002_GetListCard(int index);

static inline int contains(int i, Ov002SpriteEffect *p) {
    for (; i < SPRITE_EFFECT_SLOTS; i++, p++) {
        if (p->script && p->effectId == 0x37) {
            return 1;
        }
    }
    return 0;
}

static inline int cardCount(Ov002Animation *self) {
    return self->argument;
}

/* More than five materials cycle through three pictures, changing every 20 ticks. */
int Ov002_UpdateFusionEffect(Ov002Animation *self) {
    switch (self->step) {
    case 0:
        data_ov002_022d1a18.visible = 0;
        self->cycleMaterials = self->argument > 5;
        self->step = 1;
        self->timer = 0;
        break;
    case 1: {
        int i, offset, count, flags;
        if (self->timer < 45) {
            break;
        }
        flags = self->argument;
        if (self->cycleMaterials) {
            flags |= 0x100;
        } else if (flags > 5) {
            flags = 5;
        }
        Ov002_StartSpriteEffect(data_ov002_022d281c, 0x37, flags, 0, 0);
        count = self->argument;
        if (self->cycleMaterials) {
            if (count >= 3) {
                count = 3;
            }
        }
        sprintf(self->effects[0].path, data_ov002_022ccee4, self->cardId);
        i = 0;
        if (i < count) {
            offset = 0;
            do {
                int id = ((Ov002CardWord *)Ov002_GetListCard(i))->id;
                sprintf((char *)self->effects + (offset + sizeof(Ov002Picture)),
                        data_ov002_022ccee4, id);
                i++;
                offset += sizeof(Ov002Picture);
            } while (i < count);
        }
        self->step = 2;
        self->timer = 0;
        break;
    }
    case 2: {
        int i;
        Ov002SpriteEffect *p = data_ov002_022d281c;
        int count = cardCount(self);
        int delay;
        if (self->cycleMaterials) {
            delay = count * 20 + 60;
        } else {
            delay = count == 0 ? 75 : 105;
        }
        if (self->timer == 5) {
            Sound_PlayEffect(0x3d, -1, 0, 1);
        } else if (self->timer == delay) {
            Sound_PlayEffect(0x3e, -1, 0, 1);
        }
        if (self->cycleMaterials && count > 3) {
            int frame = self->timer;
            i = frame / 20;
            if (frame % 20 == 0 && i >= 3 && i < count) {
                int id = ((Ov002CardWord *)Ov002_GetListCard(i))->id;
                sprintf(self->effects[i % 3 + 1].path, data_ov002_022ccee4, id);
            }
        }
        if (contains(0, p)) {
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
        self->recovery = EFFECT_RECOVERY_TICKS;
        self->mode = DUEL_EFFECT_NONE;
        return 0;
    }
    self->timer += 1;
    return 1;
}
