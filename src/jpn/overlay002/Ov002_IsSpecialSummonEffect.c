#include "game/ov002_decision_cards.h"
#include "game/ov002_effect_cards.h"
#include "../game/ov002_effect.h"
#include "game/card_ids.h"
#include "../game/ov002_summon_rules.h"

typedef unsigned short u16;
extern int Card_HasGenre(int card, int genre);
int Ov002_IsSpecialSummonEffect(Ov002Effect *p) {
    if (Card_HasGenre(p->id, 3)) {
        switch (p->id) {
        case THE_FIEND_MEGACYBER:
        case 0x164c:
        case 0x17c7:
        case 0x17c8:
        case THE_TRICKY:
        case CYBER_DRAGON:
        case ELEMENTAL_HERO_BUBBLEMAN:
        case 0x196b:
        case 0x196c:
        case 0x196d:
        case 0x196e:
        case 0x19aa:
        case 0x1a37:
        case 0x1a92:
        case 0x1b39:
            return 0;
        case 0x172f:
        case 0x1aca:
            return p->category == 0;
        case MAGICAL_LABYRINTH:
        case CATHEDRAL_OF_NOBLES:
        case 0x1529:
        case CALL_OF_THE_MUMMY:
        case 0x15e0:
        case FRONTLINE_BASE:
        case 0x19d8:
        case 0x1b5c:
            return p->category == 3;
        case 0x1534:
        case HUMAN_WAVE_TACTICS:
        case CENTRIFUGAL_FIELD:
        case 0x1971:
        case 0x1972:
        case RAVIEL_LORD_OF_PHANTASMS:
            return p->category == 1;
        case PARASITE_PARACIDE:
        case 0x133b:
        case APPRENTICE_MAGICIAN:
        case 0x190a:
        case 0x197d:
        case CLOCK_TOWER_PRISON:
        case 0x1a28:
        case DESTINY_HERO_DASHER:
        case 0x1a9f:
        case 0x1b3d:
            return p->category == 2;
        case REVIVAL_JAM:
        case 0x188f:
            return p->event == 0x16;
        case JAM_BREEDING_MACHINE:
        case VAMPIRE_LORD:
        case 0x17d5:
        case SACRED_PHOENIX_OF_NEPHTHYS:
        case 0x1ad6:
        case 0x1ad7:
        case 0x1adc:
        case 0x1add:
            return p->event == 2;
        case MYSTIC_SWORDSMAN_LV2:
        case MYSTIC_SWORDSMAN_LV4:
        case ARMED_DRAGON_LV5:
        case TWO_MAN_CELL_BATTLE:
            return p->event == 5;
        case 0x15d0:
            return p->event == 6;
        case Y_DRAGON_HEAD:
        case Z_METAL_TANK:
        case 0x15ce:
        case 0x15d1:
        case 0x15d5:
        case 0x15d6:
        case 0x15d7:
        case KOITSU:
        case 0x1693:
        case HEAVY_MECH_SUPPORT_PLATFORM:
        case DOITSU:
        case 0x194b:
            if (p->slot >= 5 && p->category == 3) {
                return 1;
            }
            return 0;
        case 0x15cf:
        case 0x15d3:
        case 0x1916:
            if (p->slot >= 5 && p->targets[2] == 1) {
                return 1;
            }
            return 0;
        case FORMATION_UNION:
            return p->targets[2] == 2;
        case MACRO_COSMOS:
            return p->targets[2];
        case 0x1a1c:
            return p->targets[2] == 3;
        case THE_FIRST_SARCOPHAGUS:
            return p->event != 5 && p->targets[2] != 0;
        default:
        case 0x199e:
            return 1;
        }
    }
    return 0;
}
