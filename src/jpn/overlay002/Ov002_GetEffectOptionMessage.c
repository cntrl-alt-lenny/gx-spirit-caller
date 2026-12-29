#include "game/ov002_effect_cards.h"
#include "../game/ov002_dialog_text.h"

int Ov002_GetEffectOptionMessage(int id, int index)
{
    switch (id) {
    case MOOYAN_CURRY:
        switch (index) {
        case 0: return 0x196;
        case 1: return 0x197;
        }
        break;
    case CYBER_RAIDER:
        switch (index) {
        case 0: return 0x1c6;
        case 1: return 0x1c7;
        }
        break;
    case CARD_7_COMPLETED:
    case PYRAMID_ENERGY:
    case MYSTIK_WOK:
        switch (index) {
        case 0: return 0x198;
        case 1: return 0x199;
        }
        break;
    case THE_WINGED_DRAGON_OF_RA:
        switch (index) {
        case 0: return 0x1ad;
        case 1: return 0x1ae;
        }
        break;
    case DRAGONS_GUNFIRE:
        switch (index) {
        case 0: return 0x1a4;
        case 1: return 0x1ad;
        }
        break;
    case 0x14fd:
        switch (index) {
        case 0: return 0x1b6;
        case 1: return 0x1b7;
        }
        break;
    case OMINOUS_FORTUNETELLING:
    case VAMPIRE_LORD:
    case ORDEAL_OF_A_TRAVELER:
    case REVERSAL_QUIZ:
    case 0x1746:
        switch (index) {
        case 0: return 0x1b8;
        case 1: return 0x1b9;
        case 2: return 0x1ba;
        }
        break;
    case DON_ZALOOG:
        switch (index) {
        case 0: return 0x1a6;
        case 1: return 0x1a7;
        }
        break;
    case DARK_COFFIN:
        switch (index) {
        case 0: return 0x1aa;
        case 1: return 0x1ab;
        }
        break;
    case ENEMY_CONTROLLER:
        switch (index) {
        case 0: return 0x1be;
        case 1: return 0x1bf;
        }
        break;
    case CARD_SHUFFLE:
        switch (index) {
        case 0: return 0x1a8;
        case 1: return 0x1a9;
        }
        break;
    case 0x15cf:
        switch (index) {
        case 0: return 0x1c5;
        case 1: return 0x1cd;
        }
        break;
    case 0x15d3:
    case 0x1916:
        switch (index) {
        case 0: return 0x1c5;
        case 1: return 0x1cc;
        }
        break;
    case POISON_OF_THE_OLD_MAN:
        switch (index) {
        case 0: return 0x196;
        case 1: return 0x1a4;
        }
        break;
    case SPELL_SHIELD_TYPE_8:
        switch (index) {
        case 0: return 0x1c2;
        case 1: return 0x1c3;
        }
        break;
    case FORMATION_UNION:
        switch (index) {
        case 0: return 0x1c4;
        case 1: return 0x1c5;
        }
        break;
    case CLIFF_THE_TRAP_REMOVER:
        switch (index) {
        case 0: return 0x1af;
        case 1: return 0x1a7;
        }
        break;
    case DARK_SCORPION_CHICK_THE_YELLOW:
        switch (index) {
        case 0: return 0x1b0;
        case 1: return 0x1b1;
        case 3: return 0x1b6;
        case 4: return 0x1b7;
        }
        break;
    case JUDGMENT_OF_PHARAOH:
        switch (index) {
        case 0: return 0x1c8;
        case 1: return 0x1c9;
        }
        break;
    case DARK_SCORPION_GORG_THE_STRONG:
        switch (index) {
        case 0: return 0x1b2;
        case 1: return 0x1b3;
        }
        break;
    case DARK_SCORPION_MEANAE_THE_THORN:
        switch (index) {
        case 0: return 0x1b4;
        case 1: return 0x1b5;
        }
        break;
    case CORPSE_OF_YATA_GARASU:
        switch (index) {
        case 0: return 0x1c0;
        case 1: return 0x1c1;
        }
        break;
    case NECKLACE_OF_COMMAND:
        switch (index) {
        case 0: return 0x1c0;
        case 1: return 0x1a6;
        }
        break;
    case FUH_RIN_KA_ZAN:
        switch (index) {
        case 0: return 0x1ca;
        case 1: return 0x1cb;
        case 2: return 0x1a5;
        case 3: return 0x1c1;
        }
        break;
    case PENALTY_GAME:
        switch (index) {
        case 0: return 0x1d1;
        case 1: return 0x1d2;
        }
        break;
    case 0x19d3:
        switch (index) {
        case 0: return 0x1ce;
        case 1: return 0x1cf;
        case 2: return 0x1d0;
        }
        break;
    case 0x1a1c:
    case 0x1a32:
        switch (index) {
        case 0: return 0x1d3;
        case 1: return 0x1d4;
        case 2: return 0x1d5;
        }
        break;
    case ELEMENTAL_HERO_AIRMAN:
        switch (index) {
        case 0: return 0x1d6;
        case 1: return 0x1d7;
        }
        break;
    }
    return 0x1ac;
}
