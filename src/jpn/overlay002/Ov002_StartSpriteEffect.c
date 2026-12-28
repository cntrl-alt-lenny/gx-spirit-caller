#include "../game/ov002_board.h"
#include "../game/script_player.h"

typedef struct {
    void *resource;
    int count;
} SpriteEffectDefinition;

extern SpriteEffectDefinition gOv002_SpriteEffectDefinitions[];
extern void Ov002_ClearSpriteEffectSlot(Ov002SpriteEffect *slot);

Script *Ov002_StartSpriteEffect(Ov002SpriteEffect *slots, int effectId, unsigned int packed,
        const void *firstPosition, const void *secondPosition) {
    SpriteEffectDefinition *def = &gOv002_SpriteEffectDefinitions[effectId];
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
