#include "../game/ov002_board.h"

typedef struct {
    void *resource;
    int count;
} SpriteEffectDefinition;

extern SpriteEffectDefinition data_ov002_022ccf9c[];
extern void *Script_Open(void *script);
extern int Script_Start(void *script);
extern int Script_SetCloseCallback(void *script, void (*callback)(), void *);
extern void *Script_FindObject(void *script, int type, int index);
extern void ScriptObject_SetValue(void *object, int index, int value);
extern void Ov002_ClearSpriteEffectSlot(Ov002SpriteEffect *slot);

void *Ov002_StartSpriteEffect(Ov002SpriteEffect *slots, int effectId, unsigned int packed,
        const void *firstPosition, const void *secondPosition) {
    SpriteEffectDefinition *def = &data_ov002_022ccf9c[effectId];
    Ov002SpriteEffect *slot;
    int i;
    void *object;
    int firstValue, secondValue;
    int n;

    for (n = 0; n < SPRITE_EFFECT_SLOTS; n++) {
        if (slots[n].script == 0) {
            break;
        }
    }
    if (n == SPRITE_EFFECT_SLOTS) {
        return 0;
    }
    slot = &slots[n];
    slot->script = Script_Open(def->resource);
    slot->effectId = effectId;
    Script_Start(slots[n].script);
    Script_SetCloseCallback(slots[n].script, Ov002_ClearSpriteEffectSlot, slot);
    {
        unsigned short lo = packed;
        unsigned short hi = packed >> 16;
        firstValue = (short)lo;
        secondValue = (short)hi;
    }
    for (i = 0; i < def->count; i++) {
        object = Script_FindObject(slot->script, 3, i);
        ScriptObject_SetValue(object, 13, firstValue);
        ScriptObject_SetValue(object, 15, secondValue);
        if (firstPosition == 0) {
            ScriptObject_SetValue(object, 3, 0);
            ScriptObject_SetValue(object, 4, 0);
            ScriptObject_SetValue(object, 5, 0);
        } else {
            ScriptObject_SetValue(object, 3, ((const int *)firstPosition)[0]);
            ScriptObject_SetValue(object, 4, ((const int *)firstPosition)[1]);
            ScriptObject_SetValue(object, 5, ((const int *)firstPosition)[2]);
        }
        if (secondPosition == 0) {
            ScriptObject_SetValue(object, 6, 0);
            ScriptObject_SetValue(object, 7, 0);
            ScriptObject_SetValue(object, 8, 0);
        } else {
            ScriptObject_SetValue(object, 6, ((const int *)secondPosition)[0]);
            ScriptObject_SetValue(object, 7, ((const int *)secondPosition)[1]);
            ScriptObject_SetValue(object, 8, ((const int *)secondPosition)[2]);
        }
    }
    return slot->script;
}
