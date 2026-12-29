#include "../game/ov002_animation.h"
#include <runtime/stdio.h>

extern int gOv002_DuelInfo[];
extern char gOv002_SharedCardEffectPath[];
struct SoundEntry;
extern struct SoundEntry *Sound_PlayEffect(int sound, int slot, int value, int flags);

static inline int contains(Ov002SpriteEffect *p, int i) {
    for (; i < SPRITE_EFFECT_SLOTS; i++, p++) {
        if (p->script && p->effectId == 0x4a) {
            return 1;
        }
    }
    return 0;
}

int Ov002_UpdateMonsterShuffleEffect(Ov002Animation *self) {
    switch (self->step) {
    case 0: {
        Ov002SpriteEffect *p = gOv002_SpriteEffects.slots;
        self->monsterPlayer = (unsigned short)self->packed;
        self->monsterMask = (unsigned short)(self->packed >> 16);
        Ov002_StartSpriteEffect(p, 0x4a, (self->monsterMask & 0xff) |
                (self->monsterPlayer == gOv002_DuelInfo[1] ? 0 : 0x100), &self->position, 0);
        sprintf(self->effects[0].path, gOv002_SharedCardEffectPath);
        self->hideMonsters = 1;
        self->step = 1;
        self->timer = 0;
        break;
    }
    case 1: {
        Ov002SpriteEffect *p = gOv002_SpriteEffects.slots;
        if (self->timer == 60) {
            self->hideMonsters = 0;
            Sound_PlayEffect(0x33, -1, 0, 1);
        }
        if (contains(p, 0)) {
            break;
        }
        self->step = 2;
        self->timer = 0;
        break;
    }
    case 2:
        self->hideMonsters = 1;
        self->recovery = EFFECT_RECOVERY_TICKS;
        self->mode = DUEL_EFFECT_NONE;
        return 0;
    }
    self->timer += 1;
    return 1;
}
