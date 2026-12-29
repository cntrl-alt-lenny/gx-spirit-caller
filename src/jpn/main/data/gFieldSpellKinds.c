#include "game/ov002_extra_cards.h"
#include "../../game/card_tables.h"

/* 29 entries sorted by card ID for Ov002_FindFieldSpellEntry, then a sentinel and a zero row. */
FieldSpellKind gFieldSpellKinds[31] = {
    { 0x0000, 0 },  { FOREST, 1 },  { WASTELAND, 2 },  { MOUNTAIN, 3 },
    { SOGEN, 4 },  { UMI, 5 },  { YAMI, 6 },  { CHORUS_OF_SANCTUARY, 7 },
    { GAIA_POWER, 8 },  { UMIIRUKA, 9 },  { MOLTEN_DESTRUCTION, 10 }, { RISING_AIR_CURRENT, 11 },
    { LUMINOUS_SPARK, 12 }, { MYSTIC_PLASMA_ZONE, 13 }, { FUSION_GATE, 14 },
    { ARRAY_OF_REVEALING_LIGHT, 15 },
    { A_LEGENDARY_OCEAN, 16 }, { NECROVALLEY, 17 }, { PANDEMONIUM, 18 },
    { THE_SANCTUARY_IN_THE_SKY, 19 },
    { HARPIES_HUNTING_GROUND, 20 }, { CENTRIFUGAL_FIELD, 21 }, { SKYSCRAPER, 22 }, { CANYON, 23 },
    { CLOCK_TOWER_PRISON, 24 }, { DARK_CITY, 25 }, { MAUSOLEUM_OF_THE_EMPEROR, 26 },
    { NEO_SPACE, 27 },
    { JURASSIC_WORLD, 28 },
    { 0xffff, 0 },   /* sentinel */
    { 0x0000, 0 },   /* trailing pad */
};
