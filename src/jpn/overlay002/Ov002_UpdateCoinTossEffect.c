#include "../game/ov002_animation.h"

enum { COIN_SPRITE = 8 };

struct SoundEntry;
extern struct SoundEntry *Sound_PlayEffect(int sound, int slot, int value, int flags);

static inline int highHalf(unsigned int packed) {
    return (unsigned short)(packed >> 16);
}

/* Whether a coin sprite is still playing from the given entry on. */
static inline int coinPlaying(Ov002SpriteEffect *effect, int i) {
    for (; i < SPRITE_EFFECT_SLOTS; i++, effect++) {
        if (effect->script && effect->effectId == COIN_SPRITE) return 1;
    }
    return 0;
}

/* packed holds the number of coins, then the called side and the results, one bit a coin. */
int Ov002_UpdateCoinTossEffect(Ov002Animation *self) {
    switch (self->step) {
    case 0:
        gOv002_DuelStatus.visible = 0;
        self->fadeOtherStatsOnDetailSide = 0;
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
        calledSide = (unsigned char)(unsigned short)highHalf(packed);
        results = (unsigned char)((unsigned short)highHalf(packed) >> 8);
        Ov002_StartSpriteEffect(gOv002_SpriteEffects.slots, COIN_SPRITE,
                (unsigned char)tossCount | ((calledSide & 15) << 8) | ((results & 15) << 12), 0, 0);
        self->step = 2;
        self->timer = 0;
        break;
    }
    case 2: {
        unsigned int packed = self->packed;
        int tossCount = (unsigned short)packed;
        int calledSide = (unsigned char)(unsigned short)highHalf(packed);
        int results = (unsigned char)((unsigned short)highHalf(packed) >> 8);
        Ov002SpriteEffect *effects = gOv002_SpriteEffects.slots;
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
        if (coinPlaying(effects, 0)) {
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
