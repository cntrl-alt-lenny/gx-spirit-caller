#include "../game/ov002_battle.h"
#include "game/card_ids.h"
#include "../game/ov002_events.h"

extern unsigned int Card_GetIcon(int id);

int Ov002_IsDamageStepReplyAllowed(int id, int event) {
    if (Card_GetIcon(id) == 1) {
        return 1;
    }
    switch (id) {
    case 0x148c:
    case DARK_PALADIN:
    case 0x168f:
    case BLUE_EYES_SHINING_DRAGON:
    case 0x17c6:
    case HORUS_THE_BLACK_FLAME_DRAGON_LV8:
    case 0x183a:
    case 0x1936:
    case 0x1a24:
    case 0x1a25:
        return 1;
    }
    switch (event) {
    case EVENT_BEFORE_CALCULATION:
        switch (id) {
        case KUNAI_WITH_CHAIN:
        case METALMORPH:
        case SHADOW_SPELL:
        case GRACEFUL_DICE:
        case SKULL_DICE:
        case REINFORCEMENTS:
        case CASTLE_WALLS:
        case RUSH_RECKLESSLY:
        case THE_RELIABLE_GUARDIAN:
        case SNAKE_FANG:
        case MIRROR_WALL:
        case AQUA_CHORUS:
        case MASK_OF_WEAKNESS:
        case LIMITER_REMOVAL:
        case DEAL_OF_PHANTOM:
        case BARK_OF_DARK_RULER:
        case SHRINK:
        case BLAST_WITH_CHAIN:
        case PYRAMID_ENERGY:
        case CURSE_OF_AGING:
        case UNITY:
        case ENERGY_DRAIN:
        case MICRO_RAY:
        case RARE_METALMORPH:
        case COVERING_FIRE:
        case THE_BIG_MARCH_OF_ANIMALS:
        case RISING_ENERGY:
        case 0x19b4:
        case 0x1a60:
        case D_CHAIN:
            return 1;
        }
        break;
    case EVENT_DESTROYED:
        switch (id) {
        case TIME_MACHINE:
        case MICHIZURE:
        case ROPE_OF_LIFE:
        case HERO_SIGNAL:
        case CHTHONIAN_BLAST:
        case THE_GRAVE_OF_ENKINDLING:
        case OPTION_HUNTER:
        case DESTINY_SIGNAL:
            return 1;
        }
        break;
    case EVENT_CALCULATE_DAMAGE:
        switch (id) {
        case SANGA_OF_THE_THUNDER:
        case KAZEJIN:
        case SUIJIN:
        case INJECTION_FAIRY_LILY:
        case DESTRUCTION_PUNCH:
        case COVERING_FIRE:
        case CROSS_COUNTER:
            return 1;
        }
        break;
    case EVENT_BEFORE_DAMAGE:
        switch (id) {
        case KURIBOH:
        case NUTRIENT_Z:
            return 1;
        }
        break;
    case EVENT_DAMAGE:
        switch (id) {
        case NUMINOUS_HEALER:
        case ATTACK_AND_RECEIVE:
        case SEBEK_S_BLESSING:
        case INFERNO_TEMPEST:
        case DAMAGE_CONDENSER:
            return 1;
        }
        break;
    case 16:
        switch (id) {
        case NUMINOUS_HEALER:
        case ATTACK_AND_RECEIVE:
            return 1;
        }
        break;
    }
    return 0;
}
