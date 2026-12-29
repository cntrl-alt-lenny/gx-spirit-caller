struct Ov002EffectPoint;
struct Ov002BoardEntries;
#include "../game/ov002_animation.h"
#include "../game/script_player.h"

extern Ov002BoardView gOv002_BoardView;
extern Ov002BoardCard *Ov002_FetchBoardCardEntry(struct Ov002BoardEntries *board, int player, int area, int index);
extern int Ov002_GetDuelEffectPosition(Ov002Animation *effects, int player, int area, int index, struct Ov002EffectPoint *out);
struct SoundEntry;
extern struct SoundEntry *Sound_PlayEffect(int sound, int slot, int value, int flags);

static inline int contains(Ov002SpriteEffect *p) {
    int i;

    for (i = 0; i < SPRITE_EFFECT_SLOTS; i++, p++) {
        if (p->script && p->effectId == 0x39) {
            return 1;
        }
    }
    return 0;
}

int Ov002_UpdateSlotLinkEffect(Ov002Animation *self) {
    switch (self->step) {
    case 0: {
        Ov002SpriteEffect *array = gOv002_SpriteEffects.slots;
        Ov002BoardEntries *base = &gOv002_BoardView.entries;
        Ov002BoardCard *entry;
        Ov002EffectPoint end;
        Ov002EffectPoint start;
        void *obj;
        if (self->timer < 15) {
            break;
        }
        {
            Ov002BoardLocation *selection = &self->to;
            entry = Ov002_FetchBoardCardEntry(base, selection->player, selection->area,
                    selection->index);
        }
        {
            Ov002BoardLocation *selection = &self->from;
            Ov002_GetDuelEffectPosition(self, selection->player, selection->area, selection->index,
                    &start);
        }
        {
            Ov002BoardLocation *selection = &self->to;
            Ov002_GetDuelEffectPosition(self, selection->player, selection->area, selection->index,
                    &end);
        }
        Ov002_StartSpriteEffect(array, 0x39, entry->location.battlePosition, &start, &end);
        obj = Script_FindObject(self->main, 1, 0);
        ScriptObject_SetValue(obj, 6, end.x);
        ScriptObject_SetValue(obj, 7, end.y);
        ScriptObject_SetValue(obj, 8, end.z - 0x40);
        ScriptObject_SetValue(obj, 9, end.x);
        ScriptObject_SetValue(obj, 10, 0x60);
        ScriptObject_SetValue(obj, 11, end.z + 0x60);
        self->step = 1;
        self->timer = 0;
        break;
    }
    case 1: {
        Ov002SpriteEffect *array = gOv002_SpriteEffects.slots;
        if (self->timer == 60) {
            Sound_PlayEffect(0x3c, -1, 0, 1);
        }
        if (contains(array)) {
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
