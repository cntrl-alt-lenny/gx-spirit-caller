#include "game/ov002_extra_cards.h"
#include "../game/ov002_field.h"

int Ov002_GetFieldSpellSound(int cardId) {
    switch (cardId) {
    case FOREST:
    case GAIA_POWER:
    case JURASSIC_WORLD:
        return 0x9c;
    case WASTELAND:
    case CANYON:
        return 0x9d;
    case MOUNTAIN:
    case RISING_AIR_CURRENT:
    case HARPIES_HUNTING_GROUND:
        return 0x9e;
    case SOGEN:
        return 0x9f;
    case UMI:
    case UMIIRUKA:
    case A_LEGENDARY_OCEAN:
        return 0xa0;
    case YAMI:
    case MYSTIC_PLASMA_ZONE:
    case PANDEMONIUM:
        return 0xa1;
    case MOLTEN_DESTRUCTION:
        return 0xa2;
    case FUSION_GATE:
    case CENTRIFUGAL_FIELD:
    case NEO_SPACE:
        return 0xa3;
    case CHORUS_OF_SANCTUARY:
        return 0xa4;
    case NECROVALLEY:
    case MAUSOLEUM_OF_THE_EMPEROR:
        return 0xa5;
    case THE_SANCTUARY_IN_THE_SKY:
        return 0xa6;
    case CLOCK_TOWER_PRISON:
        return 0xa7;
    case LUMINOUS_SPARK:
        return 0xa8;
    case ARRAY_OF_REVEALING_LIGHT:
        return 0xa9;
    case SKYSCRAPER:
    case DARK_CITY:
        return 0xaa;
    default:
        return 0;
    }
}
