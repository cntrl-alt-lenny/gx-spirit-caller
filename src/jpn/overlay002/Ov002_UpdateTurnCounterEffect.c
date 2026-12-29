#include "game/ov002_ai_cards.h"
#include "../game/ov002_animation.h"
#include <runtime/stdio.h>

extern char gOv002_CardPictureNameFormat[];
struct SoundEntry;
extern struct SoundEntry *Sound_PlayEffect(int sound, int slot, int value, int flags);

static inline int contains(int i, Ov002SpriteEffect *p) {
    for (; i < SPRITE_EFFECT_SLOTS; i++, p++) {
        if (p->script && p->effectId == 14) {
            return 1;
        }
    }
    return 0;
}

int Ov002_UpdateTurnCounterEffect(Ov002Animation *self) {
    switch (self->step) {
    case 0: {
        int id = self->cardId;
        int flags = self->argument;
        int onBoard;
        Ov002BoardLocation bits;
        if (id == FINAL_COUNTDOWN) {
            flags = 20 - flags;
            if (flags > 98) {
                flags = 98;
            } else if (flags < 0) {
                flags = 0;
            }
        } else {
            if (flags > 99) {
                flags = 99;
            } else if (flags < 1) {
                flags = 1;
            }
        }
        bits = self->selected;
        onBoard = bits.area < 16;
        if (!onBoard) {
            flags |= 0x100;
        } else if (bits.area < 4) {
            flags |= 0x200;
        }
        if (id == FINAL_COUNTDOWN) {
            flags |= 0x400;
        }
        Ov002_StartSpriteEffect(gOv002_SpriteEffects.slots, 14, flags, &self->position, 0);
        sprintf(self->effects[0].path, gOv002_CardPictureNameFormat, self->cardId);
        gOv002_DuelStatus.visible = 0;
        self->outsideBoard = !onBoard;
        self->step = 1;
        self->timer = 0;
        break;
    }
    case 1: {
        Ov002SpriteEffect *p = gOv002_SpriteEffects.slots;
        if (self->cardId == FINAL_COUNTDOWN) {
            if (self->timer == 18) {
                Sound_PlayEffect(0x5b, -1, 0, 1);
            }
        } else if (self->timer == 48) {
            Sound_PlayEffect(0x5d, -1, 0, 1);
        }
        if (!contains(0, p)) {
            self->step = 2;
            self->timer = 0;
        }
        break;
    }
    case 2:
        gOv002_DuelStatus.visible = 1;
        self->outsideBoard = 0;
        self->recovery = EFFECT_RECOVERY_TICKS;
        self->mode = DUEL_EFFECT_NONE;
        return 0;
    }
    self->timer += 1;
    return 1;
}
