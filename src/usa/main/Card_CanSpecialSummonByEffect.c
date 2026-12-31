#include "game/ov002_effect_cards.h"
#include "../game/card_rules.h"
#include "../game/card_tests.h"

int Card_CanSpecialSummonByEffect(int a) {
    int result;
    if (Card_IsSpirit(a)) {
        return 0;
    }
    switch (a) {
    case MASTER_OF_DRAGON_SOLDIER:
    case 0x157e:
    case DARK_PALADIN:
    case VICTORY_DRAGON:
    case 0x1725:
    case 0x1729:
    case SKULL_DESCOVERY_KNIGHT:
    case 0x17bc:
    case ANCIENT_GEAR_GOLEM:
    case 0x18ac:
    case ELEMENTAL_HERO_FLAME_WINGMAN:
    case ELEMENTAL_HERO_THUNDER_GIANT:
    case 0x18e0:
    case DARK_DREADROUTE:
    case 0x1938:
    case 0x193b:
    case ELEMENTAL_HERO_SHINING_FLARE_WINGMAN:
    case ELEMENTAL_HERO_RAMPART_BLASTER:
    case ELEMENTAL_HERO_TEMPEST:
    case ELEMENTAL_HERO_WILDEDGE:
    case ELEMENTAL_HERO_MADBALLMAN:
    case 0x1985:
    case 0x1986:
    case ELEMENTAL_HERO_STEAM_HEALER:
    case 0x19a8:
    case CYBER_LASER_DRAGON:
    case 0x19cd:
    case 0x19ce:
    case ELEMENTAL_HERO_ERIKSHIELER:
    case 0x19f3:
    case 0x19f4:
    case 0x19ff:
    case 0x1a00:
    case 0x1a01:
    case 0x1a40:
    case CHIMERATECH_OVERDRAGON:
    case 0x1a58:
    case 0x1a62:
    case CYBERDARK_DRAGON:
    case 0x1ae1:
    case 0x1ae8:
    case 0x1b1a:
    case 0x1b2e:
    case 0x1b2f:
        return 0;
    }
    result = Card_GetSpecialSummonOnlyKind(a);
    switch (result) { case 2: case 4: return 0; }
    return 1;
}

