#include "../game/scene2d.h"

#include "../game/spirit_tables.h"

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
        SpiritEffects duelChances = gSpiritDuelChances;

        return duelChances.values[level];
    }
    case 5:
    case 6: {
        SpiritChanceFactors factors = gSpiritDuelistChanceFactors;

        return factors.byLevel[level];
    }
    case 8: {
        SpiritEffects table = gSpiritRecipeChances;

        return table.values[level];
    }
    case 10: {
        SpiritEffects cardGiftBonuses = gSpiritCardGiftBonuses;

        return cardGiftBonuses.values[level];
    }
    case 14:
    case 15: {
        SpiritEffects table = gSpiritClosetItemChances;

        return table.values[level];
    }
    case 11: {
        SpiritEffects placeRevealBonuses = gSpiritPlaceRevealBonuses;

        return placeRevealBonuses.values[level];
    }
    }
    return 0;
}
