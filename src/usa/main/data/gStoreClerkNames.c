#include "../../game/shop_labels.h"
#include "game/ov002_decision_cards.h"
#include "game/ov002_effect_cards.h"
#include "../../game/script_names.h"
#include "../../game/spirit_tables.h"
#include "game/card_ids.h"

const ClerkTable gStoreClerkNames = { { gStoreClerkNameTome, gStoreClerkNameSeiko, gStoreClerkNameSeiko } };

const SpiritEffects gSpiritDuelChances = { { 5, 10, 20 } };
const SpiritEffects gSpiritPlaceRevealBonuses = { { 3, 8, 15 } };
const SpiritEffects gSpiritClosetItemChances = { { 1, 2, 3 } };
const SpiritEffects gSpiritCardGiftBonuses = { { 5, 10, 20 } };
const SpiritEffects gSpiritRecipeChances = { { 3, 6, 10 } };
const SpiritChanceFactors gSpiritDuelistChanceFactors = { { 4505, 4915, 6144 } };

const SpiritTitleIds gPlayerTitleRequiredSpirits = { {
    76, 78, 79, 80, 81, 82, 83, 85, 86, 88, 89, 90, 91,
}, 0 };
const unsigned short gSpiritCardIds[18] = {
    DRAGON_PIPER, OSCILLO_HERO_2, STAR_BOY,
    SKELENGEL, HANE_HANE, ACROBAT_MONKEY,
    WHITE_MAGICIAN_PIKERU, SOITSU, JERRY_BEANS_MAN,
    BATTERYMAN_C, EBON_MAGICIAN_CURRAN, ADHESIVE_EXPLOSIVE,
    BEELZE_FROG, BATTERYMAN_D, BABYCERASAURUS,
    BLAST_ASMODIAN, WINGED_KURIBOH, OJAMA_YELLOW,
};

const IdList gPlayerTitleRequiredPeople = {
    {
        1, 2, 3, 4, 5, 6, 7, 8, 9, 12, 13, 14, 15, 17, 19, 25,
        27, 28, 37, 38, 41, 45, 48, 49, 53, 54, 55, 56, 57, 59, 60, 61,
        62, 63, 64, 65, 66, 67,
    },
};
