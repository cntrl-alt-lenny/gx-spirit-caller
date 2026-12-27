#include "../game/scene2d.h"

typedef struct {
    int values[3];
} SpiritEffects;

extern SavedSpirit data_021058ec[];     /* gSave.spiritStates */
extern const SpiritEffects data_020b58f8;
extern const SpiritEffects data_020b5904;
extern const SpiritEffects data_020b5910;
extern const SpiritEffects data_020b591c;
extern const SpiritEffects data_020b5928;
extern const SpiritEffects data_020b5934;

int Spirit_GetEffect(int id) {
    int active;
    int level;

    GetSystemWork();
    active = ((gSave.looks & LOOKS_SPIRIT) >> LOOKS_SPIRIT_SHIFT) - 1;
    level = data_021058ec[id].level;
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
        SpiritEffects table = data_020b58f8;

        return table.values[level];
    }
    case 5:
    case 6: {
        SpiritEffects table = data_020b5904;

        return table.values[level];
    }
    case 8: {
        SpiritEffects table = data_020b5910;

        return table.values[level];
    }
    case 10: {
        SpiritEffects table = data_020b591c;

        return table.values[level];
    }
    case 14:
    case 15: {
        SpiritEffects table = data_020b5928;

        return table.values[level];
    }
    case 11: {
        SpiritEffects table = data_020b5934;

        return table.values[level];
    }
    }
    return 0;
}
