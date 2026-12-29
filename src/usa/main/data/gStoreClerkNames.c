#include "../../game/script_names.h"
#include "../../game/spirit_tables.h"
#include "game/card_ids.h"

extern char data_020c5958[];
extern char data_020c59d0[];

const ClerkTable gStoreClerkNames = { { data_020c5958, data_020c59d0, data_020c59d0 } };

const SpiritEffects gSpirit4EffectByLevel = { { 5, 10, 20 } };
const SpiritEffects gSpirit11Effects = { { 3, 8, 15 } };
const SpiritEffects gSpiritClosetItemChances = { { 1, 2, 3 } };
const SpiritEffects gSpirit10EffectByLevel = { { 5, 10, 20 } };
const SpiritEffects gSpiritRecipeChances = { { 3, 6, 10 } };
const SpiritEffects gSpiritDuelistChanceFactors = { { 4505, 4915, 6144 } };

const SpiritTitleIds gPlayerTitleRequiredSpirits = { {
    76, 78, 79, 80, 81, 82, 83, 85, 86, 88, 89, 90, 91,
}, 0 };
const unsigned short gSpiritCardIds[] = {
    0xfce, 0xfd3, 0x11b2,
    0x11c2, 0x11c3, 0x1649,
    0x1757, 0x190b, 0x190d,
    0x191c, 0x191d, ADHESIVE_EXPLOSIVE,
    0x19cc, BATTERYMAN_D, 0x1a8f,
    BLAST_ASMODIAN, 0x18aa, 0x16b3,
};

const IdList gPlayerTitleRequiredPeople = {
    {
        1, 2, 3, 4, 5, 6, 7, 8, 9, 12, 13, 14, 15, 17, 19, 25,
        27, 28, 37, 38, 41, 45, 48, 49, 53, 54, 55, 56, 57, 59, 60, 61,
        62, 63, 64, 65, 66, 67,
    },
};
