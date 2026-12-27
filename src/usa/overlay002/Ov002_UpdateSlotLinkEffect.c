#include "../game/ov002_animation.h"

typedef struct { int key; int val; int pad; } Ent;
typedef struct { char pad0[0x14]; int n; Ent ents[1]; } Obj;
extern char data_ov002_022d1330[];
extern void *Ov002_FetchBoardCardEntry(char *board, int player, int area, int index);
extern int Ov002_GetDuelEffectPosition(Ov002Animation *effects, int player, int area, int index,
        int *out);
extern void *Script_FindObject(Obj *script, int type, int index);
extern void ScriptObject_SetValue(void *object, int index, int value);
extern int Sound_PlayEffect(int sound, int slot, int value, int flags);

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
        Ov002SpriteEffect *array = data_ov002_022d281c;
        char *base = data_ov002_022d1330;
        Ov002BoardCard *entry;
        int end[3];
        int start[3];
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
                    start);
        }
        {
            Ov002BoardLocation *selection = &self->to;
            Ov002_GetDuelEffectPosition(self, selection->player, selection->area, selection->index,
                    end);
        }
        Ov002_StartSpriteEffect(array, 0x39, entry->location.battlePosition, start, end);
        obj = Script_FindObject(self->main, 1, 0);
        ScriptObject_SetValue(obj, 6, end[0]);
        ScriptObject_SetValue(obj, 7, end[1]);
        ScriptObject_SetValue(obj, 8, end[2] - 0x40);
        ScriptObject_SetValue(obj, 9, end[0]);
        ScriptObject_SetValue(obj, 10, 0x60);
        ScriptObject_SetValue(obj, 11, end[2] + 0x60);
        self->step = 1;
        self->timer = 0;
        break;
    }
    case 1: {
        Ov002SpriteEffect *array = data_ov002_022d281c;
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
