#include "../game/scene2d.h"

typedef struct {
    int values[3];
} SpiritEffects;

extern SavedSpirit gSave_SpiritStates[];     /* gSave.spiritStates */
extern const SpiritEffects gSpirit4EffectByLevel;
extern const SpiritEffects gSpiritDuelistChanceFactors;
extern const SpiritEffects gSpiritRecipeChances;
extern const SpiritEffects gSpirit10EffectByLevel;
extern const SpiritEffects gSpiritClosetItemChances;
extern const SpiritEffects gSpirit11Effects;

int Spirit_GetEffect(int id) {
    int active;
    int level;

    GetSystemWork();
    active = ((gSave.looks & LOOKS_SPIRIT) >> LOOKS_SPIRIT_SHIFT) - 1;
    level = gSave_SpiritStates[id].level;
    if (active != id) {
        switch (id) {
        case 4:
        case 8:
        case 10:
        case 11:
        case 14:
        case 15:
            return 0;
        case 5:
        case 6:
            return 0x1000;
        }
    }

    switch (id) {
    case 4: {
        SpiritEffects table = gSpirit4EffectByLevel;

        return table.values[level];
    }
    case 5:
    case 6: {
        SpiritEffects table = gSpiritDuelistChanceFactors;

        return table.values[level];
    }
    case 8: {
        SpiritEffects table = gSpiritRecipeChances;

        return table.values[level];
    }
    case 10: {
        SpiritEffects table = gSpirit10EffectByLevel;

        return table.values[level];
    }
    case 14:
    case 15: {
        SpiritEffects table = gSpiritClosetItemChances;

        return table.values[level];
    }
    case 11: {
        SpiritEffects table = gSpirit11Effects;

        return table.values[level];
    }
    }
    return 0;
}
