struct Ov002EffectPoint;
struct Ov002BoardEntries;
#include "game/ov002_ai_cards.h"
#include "../game/ov002_animation.h"

enum { TRIBUTE_SPRITE_EFFECT = 0x3a, FUSION_SPRITE_EFFECT = 0x36 };
#define MATERIAL_SPRITE_EFFECT(argument) \
    ((argument) == 0 ? TRIBUTE_SPRITE_EFFECT : FUSION_SPRITE_EFFECT)

extern Ov002BoardView gOv002_BoardView;
extern Ov002BoardCard *Ov002_FetchBoardCardEntry(Ov002BoardEntries *board, int player,
        int area, int index);
extern int Ov002_GetDuelEffectPosition(Ov002Animation *effects, int player, int area,
        int index, Ov002EffectPoint *out);
struct SoundEntry;
extern struct SoundEntry *Sound_PlayEffect(int sound, int slot, int value, int flags);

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
        Ov002SpriteEffect *array = gOv002_SpriteEffects.slots;
        Ov002BoardCard *entry = Ov002_FetchBoardCardEntry(&gOv002_BoardView.entries,
                selection.player,
                selection.area, selection.index);
        int flags;

        if (self->timer < 15) {
            break;
        }
        Ov002_GetDuelEffectPosition(self, selection.player, selection.area, selection.index,
                &self->position);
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
        Ov002_StartSpriteEffect(array, MATERIAL_SPRITE_EFFECT(self->argument), flags,
                &self->position, 0);
        self->materialIds[self->nextMaterial] = entry->active ? entry->cardId : KURIBOH;
        (self->nextMaterial)++;
        if (self->nextMaterial >= 5) {
            self->nextMaterial = 0;
        }
        self->signalMaterial = 0;
        self->step = 1;
        self->timer = 0;
        break;
    }
    case 1: {
        Ov002SpriteEffect *array = gOv002_SpriteEffects.slots;
        if (self->timer == 3) {
            Sound_PlayEffect(0x3f, -1, 0, 1);
        } else if ((self->argument == 0 && self->timer == 45) || (self->argument != 0 &&
                self->timer == 25)) {
            self->signalMaterial = 1;
        }
        if (contains(array, MATERIAL_SPRITE_EFFECT(self->argument))) {
            break;
        }
        self->step = 2;
        self->timer = 0;
        break;
    }
    case 2:
        self->signalMaterial = 0;
        self->recovery = EFFECT_RECOVERY_TICKS;
        self->hideCardTicks = 3;
        self->mode = DUEL_EFFECT_NONE;
        return 0;
    }
    self->timer += 1;
    return 1;
}
