struct Ov002BoardEntries;
#include "../game/ov002_animation.h"
#include <runtime/stdio.h>

extern Ov002BoardView gOv002_BoardView;
extern char gOv002_CardPictureNameFormat[];
extern Ov002BoardCard *Ov002_FetchBoardCardEntry(struct Ov002BoardEntries *board, int player, int area, int index);
struct SoundEntry;
extern struct SoundEntry *Sound_PlayEffect(int sound, int slot, int value, int flags);

static inline int contains(Ov002SpriteEffect *p, int i) {
    for (; i < SPRITE_EFFECT_SLOTS; i++, p++) {
        if (p->script && p->effectId == 0x34) {
            return 1;
        }
    }
    return 0;
}

int Ov002_UpdateRemovalEffect(Ov002Animation *self) {
    switch (self->step) {
    case 0: {
        Ov002BoardLocation selection = self->selected;
        Ov002BoardCard *entry = Ov002_FetchBoardCardEntry(&gOv002_BoardView.entries, selection.player,
                selection.area, selection.index);
        Ov002_StartSpriteEffect(gOv002_SpriteEffects.slots, 0x34, 0, &self->position, 0);
        {
            char *dest = self->effects[0].path;
            int shownId;
            if (entry->active && !entry->location.faceUp) {
                shownId = 0;
            } else {
                shownId = self->cardId;
            }
            sprintf(dest, gOv002_CardPictureNameFormat, shownId);
        }
        gOv002_DuelStatus.visible = 0;
        self->step = 1;
        self->timer = 0;
        break;
    }
    case 1: {
        Ov002SpriteEffect *p = gOv002_SpriteEffects.slots;
        if (self->timer == 15) {
            Sound_PlayEffect(0x4e, -1, 0, 1);
        }
        if (contains(p, 0)) {
            break;
        }
        self->step = 2;
        self->timer = 0;
        break;
    }
    case 2:
        gOv002_DuelStatus.visible = 1;
        self->recovery = EFFECT_RECOVERY_TICKS;
        self->hideCardTicks = 3;
        self->mode = DUEL_EFFECT_NONE;
        return 0;
    }
    self->timer += 1;
    return 1;
}
