#include "../game/ov002_animation.h"
#include <runtime/stdio.h>

extern char gOv002_CardPictureNameFormat[];
extern char gOv002_SharedCardEffectPath[];
extern int Card_GetFrame(int id);
struct SoundEntry;
extern struct SoundEntry *Sound_PlayEffect(int sound, int slot, int value, int flags);

static inline int map_kind(int value) {
    if (value == 8) {
        return 0;
    }
    if (value == 7) {
        return 1;
    }
    if (value == 3) {
        return 3;
    }
    if (value == 2) {
        return 4;
    }
    return 2;
}

static inline int contains(Ov002SpriteEffect *p, int onBoard) {
    int i;

    for (i = 0; i < SPRITE_EFFECT_SLOTS; i++, p++) {
        if (p->script && p->effectId == (onBoard ? 0x30 : 0x31)) {
            return 1;
        }
    }
    return 0;
}

int Ov002_UpdateActivationEffect(Ov002Animation *self) {
    switch (self->step) {
    case 0: {
        Ov002BoardLocation selection = self->selected;
        Ov002SpriteEffect *array = gOv002_SpriteEffects.slots;
        int onBoard = selection.area < 16 ? 1 : 0;
        int kind;
        int spriteFlags;
        kind = map_kind(Card_GetFrame(self->cardId));
        spriteFlags = selection.area == GRAVE ? 0x100 : 0;
        spriteFlags |= kind;
        Ov002_StartSpriteEffect(array, onBoard ? 0x30 : 0x31, spriteFlags, &self->position, 0);
        sprintf(self->effects[0].path, gOv002_CardPictureNameFormat, self->cardId);
        sprintf(self->effects[1].path, gOv002_SharedCardEffectPath);
        if (onBoard) {
            Sound_PlayEffect(0x41, -1, 0, 1);
        }
        gOv002_DuelStatus.visible = 0;
        self->outsideBoard = onBoard ? 0 : 1;
        self->step = 1;
        self->timer = 0;
        break;
    }
    case 1: {
        Ov002BoardLocation selection = self->selected;
        Ov002SpriteEffect *array = gOv002_SpriteEffects.slots;
        int onBoard = selection.area < 16 ? 1 : 0;
        if (!onBoard && self->timer == 45) {
            Sound_PlayEffect(0x41, -1, 0, 1);
        }
        if (contains(array, onBoard)) {
            break;
        }
        self->step = 2;
        self->timer = 0;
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
