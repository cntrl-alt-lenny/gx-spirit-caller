#include "game/ov002_ai_cards.h"
#include "../game/ov002_animation.h"
#include <runtime/stdio.h>

extern char data_ov002_022d1330[];
extern char data_ov002_022ccee4[];
extern char data_ov002_022ccef8[];
extern void *Ov002_FetchBoardCardEntry(char *board, int player, int area, int index);
extern int Sound_PlayEffect(int sound, int slot, int value, int flags);

static inline int contains(int i, Ov002SpriteEffect *p) {
    for (; i < SPRITE_EFFECT_SLOTS; i++, p++) {
        if (p->script && p->effectId == 0x4b) {
            return 1;
        }
    }
    return 0;
}

int Ov002_UpdateRevealEffect(Ov002Animation *self) {
    switch (self->step) {
    case 0: {
        Ov002BoardLocation selection = self->selected;
        Ov002BoardCard *entry = Ov002_FetchBoardCardEntry(data_ov002_022d1330, selection.player,
                selection.area, selection.index);
        Ov002_StartSpriteEffect(data_ov002_022d281c, 0x4b, 0, &self->position, 0);
        {
            char *dest = self->effects[3].path;
            int shownId;
            if (entry->active) {
                shownId = entry->cardId;
            } else {
                shownId = KURIBOH;
            }
            sprintf(dest, data_ov002_022ccee4, shownId);
        }
        sprintf(self->effects[4].path, data_ov002_022ccef8);
        data_ov002_022d1a18.visible = 0;
        self->revealed = 0;
        self->step = 1;
        self->timer = 0;
        break;
    }
    case 1: {
        Ov002SpriteEffect *p = data_ov002_022d281c;
        if (self->timer == 33) {
            Sound_PlayEffect(0x33, -1, 0, 1);
        }
        if (self->timer == 45) {
            self->revealed = 1;
        }
        if (contains(0, p)) {
            break;
        }
        self->step = 2;
        self->timer = 0;
        break;
    }
    case 2:
        data_ov002_022d1a18.visible = 1;
        self->revealed = 0;
        self->recovery = EFFECT_RECOVERY_TICKS;
        self->mode = DUEL_EFFECT_NONE;
        return 0;
    }
    self->timer += 1;
    return 1;
}
