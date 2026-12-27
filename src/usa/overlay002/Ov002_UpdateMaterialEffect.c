#include "game/ov002_ai_cards.h"
#include "../game/ov002_animation.h"

extern char data_ov002_022d1330[];
extern void *Ov002_FetchBoardCardEntry(char *board, int player, int area, int index);
extern int Ov002_GetDuelEffectPosition(Ov002Animation *effects, int player, int area, int index,
        int *out);
extern int Sound_PlayEffect(int sound, int slot, int value, int flags);

static inline int contains(Ov002SpriteEffect *p, int id) {
    int i;

    for (i = 0; i < SPRITE_EFFECT_SLOTS; i++, p++) {
        if (p->script && p->effectId == id) {
            return 1;
        }
    }
    return 0;
}

/* A zero argument marks a tribute. Non-zero selects the fusion material effect. */
int Ov002_UpdateMaterialEffect(Ov002Animation *self) {
    switch (self->step) {
    case 0: {
        Ov002BoardLocation selection = self->selected;
        Ov002SpriteEffect *array = data_ov002_022d281c;
        Ov002BoardCard *entry = Ov002_FetchBoardCardEntry(data_ov002_022d1330, selection.player,
                selection.area, selection.index);
        int flags;
        if (self->timer < 15) {
            break;
        }
        Ov002_GetDuelEffectPosition(self, selection.player, selection.area, selection.index,
                &self->position.x);
        if (self->argument == 0) {
            int flag;
            if (entry->active == 0) {
                flag = 4;
            } else {
                flag = entry->location.battlePosition ? 2 : 0;
            }
            flags = selection.area == HAND ? 1 : 0;
            flags |= flag;
        } else {
            flags = selection.area == HAND ? 1 : 0;
        }
        Ov002_StartSpriteEffect(array, self->argument == 0 ? 0x3a : 0x36, flags, &self->position,
                0);
        self->materialIds[self->nextMaterial] = entry->active ? entry->cardId : KURIBOH;
        (self->nextMaterial)++;
        if (self->nextMaterial >= 5) {
            self->nextMaterial = 0;
        }
        self->unkD34 = 0;
        self->step = 1;
        self->timer = 0;
        break;
    }
    case 1: {
        Ov002SpriteEffect *array = data_ov002_022d281c;
        if (self->timer == 3) {
            Sound_PlayEffect(0x3f, -1, 0, 1);
        } else if ((self->argument == 0 && self->timer == 45) || (self->argument != 0 &&
                self->timer == 25)) {
            self->unkD34 = 1;
        }
        if (contains(array, self->argument == 0 ? 0x3a : 0x36)) {
            break;
        }
        self->step = 2;
        self->timer = 0;
        break;
    }
    case 2:
        self->unkD34 = 0;
        self->recovery = EFFECT_RECOVERY_TICKS;
        self->hideCardTicks = 3;
        self->mode = DUEL_EFFECT_NONE;
        return 0;
    }
    self->timer += 1;
    return 1;
}
