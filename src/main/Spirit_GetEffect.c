#include "game/scene2d.h"

#include "game/spirit_tables.h"

/* The effect of spirit `id` (counted from 0) at its level. Only the spirit that is with the
 * player has one; the others give 0, or a factor of 1.0 (0x1000) for spirits 5 and 6. */
int Spirit_GetEffect(int id) {
    int active;
    int level;

    GetSystemWork();
    active = ((gSave.looks & LOOKS_SPIRIT) >> LOOKS_SPIRIT_SHIFT) - 1;
    level = gSave.spiritStates[id].level;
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
        SpiritEffects effects = gSpiritDuelChances;

        return effects.values[level];
    }
    case 5:
    case 6: {
        SpiritChanceFactors factors = gSpiritDuelistChanceFactors;

        return factors.byLevel[level];
    }
    case 8: {
        SpiritEffects effects = gSpiritRecipeChances;

        return effects.values[level];
    }
    case 10: {
        SpiritEffects effects = gSpiritCardGiftBonuses;

        return effects.values[level];
    }
    case 14:
    case 15: {
        SpiritEffects effects = gSpiritClosetItemChances;

        return effects.values[level];
    }
    case 11: {
        SpiritEffects effects = gSpiritPlaceRevealBonuses;

        return effects.values[level];
    }
    }
    return 0;
}
