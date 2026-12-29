#include "../game/ov002_animation.h"
#include <runtime/stdio.h>

extern int gOv002_ExodiaCardIds[];
extern char gOv002_CardPictureNameFormat[];
struct SoundEntry;
extern struct SoundEntry *Sound_PlayEffect(int sound, int slot, int value, int flags);
extern int Sound_SetVolume(int id, int volume, unsigned short frames);

static inline int IsFirstEffectRunning(int i, Ov002SpriteEffect *effect) {
    for (; i < SPRITE_EFFECT_SLOTS; i++, effect++) {
        if (effect->script && effect->effectId == 0x15) {
            return 1;
        }
    }
    return 0;
}

/* One frame of the Exodia win animation. Returns 0 once it is over. */
int Ov002_UpdateExodiaEffect(Ov002Animation *self) {
    switch (self->step) {
    case 0:
        gOv002_DuelStatus.visible = 0;
        self->step = 1;
        self->timer = 0;
        break;
    case 1:
        if (self->timer == 8) {
            Sound_SetVolume(gOv002_DuelScene.music, 0, 30);
        }
        if (self->timer == 39) {
            Sound_PlayEffect(0x2d, -1, 0, 1);
        }
        if (self->timer >= 45) {
            int i;
            char *path;
            Ov002_StartSpriteEffect(gOv002_SpriteEffects.slots, 0x15, 0, 0, 0);
            path = (char *)self->effects;
            /* The picture paths of the five pieces of Exodia. */
            for (i = 0; i < 5; i++, path += sizeof(Ov002Picture)) {
                sprintf(path, gOv002_CardPictureNameFormat, gOv002_ExodiaCardIds[i]);
            }
            self->step = 2;
            self->timer = 0;
        }
        break;
    case 2: {
        Ov002SpriteEffect *effects = gOv002_SpriteEffects.slots;
        if (self->timer == 55 || self->timer == 70 || self->timer == 85 || self->timer == 100 ||
                self->timer == 115) {
            Sound_PlayEffect(0x52, -1, 0, 1);
        }
        if (self->timer == 190) {
            Sound_PlayEffect(0x50, -1, 0, 1);
        }
        if (IsFirstEffectRunning(0, effects)) {
            break;
        }
        Ov002_StartSpriteEffect(effects, 0x16, 0, 0, 0);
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
        gOv002_DuelStatus.visible = 1;
        self->recovery = EFFECT_RECOVERY_TICKS;
        self->mode = DUEL_EFFECT_NONE;
        return 0;
    }
    self->timer += 1;
    return 1;
}
