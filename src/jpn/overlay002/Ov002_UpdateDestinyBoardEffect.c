#include "../game/ov002_animation.h"

typedef struct { int key; int val; int pad; } Ent;
typedef struct { char pad0[0x14]; int n; Ent ents[1]; } Obj;
extern int gSharedState[];
extern void *Script_FindObject(Obj *script, int type, int index);
extern void ScriptObject_SetValue(void *object, int index, int value);
extern int Sound_PlayEffect(int sound, int slot, int value, int flags);

static inline int contains(int i, Ov002SpriteEffect *p, int id) {
    for (; i < SPRITE_EFFECT_SLOTS; i++, p++) {
        if (p->script && p->effectId == id) {
            return 1;
        }
    }
    return 0;
}

int Ov002_UpdateDestinyBoardEffect(Ov002Animation *self) {
    switch (self->step) {
    case 0:
        data_ov002_022d1a18.visible = 0;
        self->step = 1;
        self->timer = 0;
        break;
    case 1: {
        if (self->timer < 45) {
            break;
        }
        Ov002SpriteEffect *array = data_ov002_022d281c;
        Obj *obj;
        void *value;
        int id;
        if (gSharedState[13] == 0) {
            id = 0x3d;
        } else {
            id = 0x18;
        }
        obj = Ov002_StartSpriteEffect(array, id, self->argument, 0, 0);
        value = Script_FindObject(obj, 6, 0);
        ScriptObject_SetValue(value, 13, self->argument);
        self->step = 2;
        self->timer = 0;
        break;
    }
    case 2: {
        Ov002SpriteEffect *p = data_ov002_022d281c;
        if (self->argument == 5) {
            if (self->timer == 9 || self->timer == 24 || self->timer == 39 || self->timer == 54 ||
                    self->timer == 69) {
                Sound_PlayEffect(0x5b, -1, 0, 1);
            }
            if (self->timer == 180) {
                Sound_PlayEffect(0x5c, -1, 0, 1);
            }
        } else if (self->timer == 24) {
            Sound_PlayEffect(0x60, -1, 0, 1);
        }
        if (contains(0, p, gSharedState[13] == 0 ? 0x3d : 0x18)) {
            break;
        }
        self->step = 3;
        self->timer = 0;
        break;
    }
    case 3:
        if (self->timer < 15) {
            break;
        }
        self->step = 4;
        self->timer = 0;
        break;
    case 4:
        data_ov002_022d1a18.visible = 1;
        self->recovery = EFFECT_RECOVERY_TICKS;
        self->mode = DUEL_EFFECT_NONE;
        return 0;
    }
    self->timer += 1;
    return 1;
}
