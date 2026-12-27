#include "../game/ov002_animation.h"

extern int Sound_PlayEffect(int sound, int slot, int value, int flags);

static inline int high(unsigned int packed) {
    return (unsigned short)(packed >> 16);
    } static inline int contains(Ov002SpriteEffect *p, int i) { for (; i < SPRITE_EFFECT_SLOTS; i++,
            p++) { if (p->script && p->effectId == 8)return 1;
    } return 0;
}

int Ov002_UpdateCoinTossEffect(Ov002Animation *self) {
    switch (self->step) {
    case 0:
        data_ov002_022d1a18.visible = 0;
        self->unkC48 = 0;
        self->step = 1;
        self->timer = 0;
        break;
    case 1: {
        unsigned int packed;
        int tossCount, calledSide, results;
        if (self->timer < 15) {
            break;
        }
        packed = self->packed;
        tossCount = (unsigned short)packed;
        calledSide = (unsigned char)(unsigned short)high(packed);
        results = (unsigned char)((unsigned short)high(packed) >> 8);
        Ov002_StartSpriteEffect(data_ov002_022d281c, 8, (unsigned char)tossCount | ((calledSide &
                15) << 8) | ((results & 15) << 12), 0, 0);
        self->step = 2;
        self->timer = 0;
        break;
    }
    case 2: {
        unsigned int packed = self->packed;
        int tossCount = (unsigned short)packed;
        int calledSide = (unsigned char)(unsigned short)high(packed);
        int results = (unsigned char)((unsigned short)high(packed) >> 8);
        Ov002SpriteEffect *p = data_ov002_022d281c;
        int frame = self->timer;
        if (frame == 45 || frame == 99) {
            Sound_PlayEffect(0x37, -1, 0, 1);
        }
        if (tossCount != 1) {
            frame = self->timer;
            if (frame == 35 || frame == 55 || frame == 89 || frame == 109) {
                Sound_PlayEffect(0x37, -1, 0, 1);
            }
        }
        if (self->timer == 165) {
            int matched = 0;
            int i;
            for (i = 0; i < tossCount; i++) {
                if ((calledSide & 1) == ((results >> i) & 1)) {
                    matched = 1;
                    break;
                }
            }
            if (matched) {
                Sound_PlayEffect(0x4a, -1, 0, 1);
            }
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
