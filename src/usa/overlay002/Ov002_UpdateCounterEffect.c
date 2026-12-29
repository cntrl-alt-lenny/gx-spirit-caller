struct Ov002BoardEntries;
#include "../game/ov002_animation.h"

extern Ov002BoardView gOv002_BoardView;
extern Ov002BoardCard *Ov002_FetchBoardCardEntry(struct Ov002BoardEntries *board, int player, int area, int index);
struct SoundEntry;
extern struct SoundEntry *Sound_PlayEffect(int sound, int slot, int value, int flags);

static inline int pack(int high, int low) {
    unsigned short a = high;
    unsigned short b = low;

    return (a << 16) | b;
    } static inline int contains(Ov002SpriteEffect *p, int i,
            int id) { for (; i < SPRITE_EFFECT_SLOTS; i++, p++) { if (p->script &&
            p->effectId == id)return 1;
    } return 0;
}

int Ov002_UpdateCounterEffect(Ov002Animation *self) {
    switch (self->step) {
    case 0: {
        unsigned short lo, hi;
        int magnitude, decrease, total;
        Ov002BoardCard *entry;
        int flags, upper;
        if (self->timer < 15) {
            break;
        }
        lo = (unsigned short)self->packed;
        magnitude = lo & 255;
        decrease = (lo >> 8) & 255;
        hi = (unsigned short)(self->packed >> 16);
        total = hi & 255;
        if (magnitude > 99) {
            magnitude = 99;
        }
        if (total > 99) {
            total = 99;
            magnitude = 0;
        }
        Ov002BoardLocation selection = self->selected;
        entry = Ov002_FetchBoardCardEntry(&gOv002_BoardView.entries, selection.player, selection.area,
                selection.index);
        Ov002SpriteEffect *array = gOv002_SpriteEffects.slots;
        int rotationFlag = entry->location.battlePosition ? 0x200 : 0;
        int lowFlags = magnitude | (decrease ? 0x100 : 0);
        int modeFlag = self->counterKind == 2 ? 0x400 : 0;
        flags = (lowFlags | rotationFlag) | modeFlag;
        upper = total;
        Ov002_StartSpriteEffect(array, self->counterKind == 0 ? 15 : 63, pack(upper, flags),
                &self->position, 0);
        gOv002_DuelStatus.visible = 0;
        self->step = 1;
        self->timer = 0;
        break;
    }
    case 1: {
        Ov002SpriteEffect *p = gOv002_SpriteEffects.slots;
        if (((unsigned short)self->argument >> 8) & 255) {
            if (self->timer == 27) {
                Sound_PlayEffect(0x58, -1, 0, 1);
            }
        } else {
            if (self->timer == 72) {
                Sound_PlayEffect(0x59, -1, 0, 1);
            }
        }
        if (contains(p, 0, self->counterKind == 0 ? 15 : 63)) {
            break;
        }
        self->step = 2;
        self->timer = 0;
        break;
    }
    case 2:
        gOv002_DuelStatus.visible = 1;
        self->recovery = EFFECT_RECOVERY_TICKS;
        self->mode = DUEL_EFFECT_NONE;
        return 0;
    }
    self->timer += 1;
    return 1;
}
