struct Ov002BoardEntries;
#include "../game/ov002_animation.h"

extern Ov002BoardView gOv002_BoardView;
extern Ov002BoardCard *Ov002_FetchBoardCardEntry(struct Ov002BoardEntries *board, int player, int area, int index);
struct SoundEntry;
extern struct SoundEntry *Sound_PlayEffect(int sound, int slot, int value, int flags);

static inline int contains(int i) {
    Ov002SpriteEffect *p = gOv002_SpriteEffects.slots;

    for (; i < SPRITE_EFFECT_SLOTS; i++, p++) {
        if (p->script && p->effectId == 0x1c) {
            return 1;
        }
    }
    return 0;
}

int Ov002_UpdatePlacementEffect(Ov002Animation *self) {
    switch (self->step) {
    case 0: {
        Ov002BoardLocation selection = self->selected;
        Ov002BoardCard *entry = Ov002_FetchBoardCardEntry(&gOv002_BoardView.entries, selection.player,
                selection.area, selection.index);
        Ov002_StartSpriteEffect(gOv002_SpriteEffects.slots, 0x1c, entry->location.battlePosition,
                &self->position, 0);
        Sound_PlayEffect(0x92, -1, 0, 1);
        self->step = 1;
        self->timer = 0;
        break;
    }
    case 1: {
        if (contains(0)) {
            break;
        }
        self->step = 2;
        self->timer = 0;
        break;
    }
    case 2:
        self->recovery = EFFECT_RECOVERY_TICKS;
        self->mode = DUEL_EFFECT_NONE;
        return 0;
    }
    self->timer += 1;
    return 1;
}
