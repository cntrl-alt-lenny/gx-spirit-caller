#include "../game/ov002_animation.h"

extern char data_ov002_022d1330[];
extern void *Ov002_FetchBoardCardEntry(char *board, int player, int area, int index);
extern int Sound_PlayEffect(int sound, int slot, int value, int flags);

static inline int contains(int i) {
    Ov002SpriteEffect *p = data_ov002_022d281c;

    for (; i < SPRITE_EFFECT_SLOTS; i++, p++) {
        if (p->script && p->effectId == 0x35) {
            return 1;
        }
    }
    return 0;
}

int Ov002_UpdateNegationEffect(Ov002Animation *self) {
    switch (self->step) {
    case 0: {
        Ov002SpriteEffect *array = data_ov002_022d281c;
        Ov002BoardLocation selection = self->selected;
        Ov002BoardCard *entry = Ov002_FetchBoardCardEntry(data_ov002_022d1330, selection.player,
                selection.area, selection.index);
        int rotated = entry->location.battlePosition ? 1 : 0;
        int zoneFlag = self->sameZone != 0 ? 2 : 0;
        Ov002_StartSpriteEffect(array, 0x35, zoneFlag | rotated, &self->position, 0);
        Sound_PlayEffect(0x93, -1, 0, 1);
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
