#include "game/ov002_decision_cards.h"
#include "../game/ov002_effect_steps.h"

/* Whether the effect can destroy a monster. Some answers depend on the targets, on the field, or
 * on the effect before this one in the array (effect - 1). */
int Ov002_CanEffectDestroyMonster(Ov002Effect *effect) {
    int i;

    switch (effect->id) {
    case DREAM_CLOWN:
    case DARK_HOLE:
    case RAIGEKI:
    case 0x1147:
    case DRAGON_SEEKER:
    case MAN_EATER_BUG:
    case WARRIOR_ELIMINATION:
    case ETERNAL_REST:
    case ACID_RAIN:
    case ERADICATING_AEROSOL:
    case BREATH_OF_LIGHT:
    case ETERNAL_DRAUGHT:
    case HOUSE_OF_ADHESIVE_TAPE:
    case EATGABOON:
    case WIDESPREAD_RUIN:
    case THE_LAST_WARRIOR_FROM_ANOTHER_PLANET:
    case TRAGEDY:
    case FISSURE:
    case TRAP_HOLE:
    case TWO_PRONGED_ATTACK:
    case 0x12f7:
    case TRIBUTE_TO_THE_DOOMED:
    case LAST_DAY_OF_WITCH:
    case EXILE_OF_THE_WICKED:
    case MIRROR_FORCE:
    case CYBER_JAR:
    case MICHIZURE:
    case NOBLEMAN_OF_CROSSOUT:
    case OBELISK_THE_TORMENTOR:
    case SLIFER_THE_SKY_DRAGON:
    case RING_OF_DESTRUCTION:
    case KING_TIGER_WANGHU:
    case TORRENTIAL_TRIBUTE:
    case 0x1413:
    case THOUSAND_KNIVES:
    case MYSTIC_BOX:
    case 0x1436:
    case 0x143d:
    case 0x1440:
    case OFFERINGS_TO_THE_DOOMED:
    case LIGHTNING_VORTEX:
    case MAKIU:
    case JOWGEN_THE_SPIRITUALIST:
    case 0x14c5:
    case EXILED_FORCE:
    case BURST_BREATH:
    case BLAST_HELD_BY_A_TRIBUTE:
    case BOTTOMLESS_TRAP_HOLE:
    case NEEDLE_CEILING:
    case GILFORD_THE_LIGHTNING:
    case NEWDORIA:
    case 0x1591:
    case PINEAPPLE_BLAST:
    case YZ_TANK_DRAGON:
    case 0x1613:
    case TRIBE_INFECTING_VIRUS:
    case 0x164b:
    case TOKEN_THANKSGIVING:
    case REALLY_ETERNAL_REST:
    case SOUL_TAKER:
    case 0x1695:
    case SAKURETSU_ARMOR:
    case 0x16c0:
    case CHAOS_END:
    case THUNDER_CRASH:
    case SMASHING_GROUND:
    case DESTRUCTION_RING:
    case ZABORG_THE_THUNDER_MONARCH:
    case 0x1758:
    case BURST_STREAM_OF_DESTRUCTION:
    case SHIELD_CRASH:
    case SPECIAL_HURRICANE:
    case ORDER_TO_CHARGE:
    case THE_LAW_OF_THE_NORMAL:
    case ARMED_DRAGON_LV7:
    case 0x17ea:
    case HAMMER_SHOT:
    case BIG_WAVE_SMALL_WAVE:
    case 0x1868:
    case 0x186a:
    case 0x186b:
    case ASSAULT_ON_GHQ:
    case 0x18be:
    case ELEMENTAL_HERO_THUNDER_GIANT:
    case 0x18d6:
    case TOKEN_FEASTEVIL:
    case WINGED_KURIBOH_LV10:
    case D_D_TRAP_HOLE:
    case OJAMUSCLE:
    case CHTHONIAN_BLAST:
    case DARK_WORLD_LIGHTNING:
    case WEED_OUT:
    case CLAY_CHARGE:
    case ARMED_DRAGON_LV10:
    case CYBER_LASER_DRAGON:
    case GENERATION_SHIFT:
    case 0x19f4:
    case DESTINY_HERO_DREADMASTER:
    case 0x1a09:
    case GRAND_CONVERGENCE:
    case ANCIENT_GEAR_EXPLOSIVE:
    case 0x1acc:
    case FLASH_OF_THE_FORBIDDEN_SPELL:
    case JUSTI_BREAK:
    case BLACK_HORN_OF_HEAVEN:
    case EDGE_HAMMER:
    case D_COUNTER:
    case 0x1b3e:
    case 0x1b45:
    case 0x1b46:
    case 0x1b47:
    case 0x1b48:
    case 0x1b49:
    case 0x1b4a:
    case 0x1b52:
    case 0x1b60:
    case 0x1b63:
    case 0x1b64:
    case 0x1b68:
        return 1;
    case CRUSH_CARD_VIRUS:
    case DECK_DEVASTATION_VIRUS:
        for (i = 0; i <= LAST_MONSTER_SLOT; i++) {
            int other = 1 - effect->player;

            if (SLOT(other, i).card.id && SLOT(other, i).faceUp) {
                int result = 0;

                switch (effect->id) {
                case CRUSH_CARD_VIRUS:
                    result = Ov002_GetSlotAttack(other, i) >= 1500;
                    break;
                case DECK_DEVASTATION_VIRUS:
                    result = Ov002_GetSlotAttack(other, i) <= 1500;
                    break;
                }
                if (result) {
                    return 1;
                }
            }
        }
        break;
    case FINAL_DESTINY:
    case 0x15ef:
    case MEGA_TON_MAGICAL_CANNON:
    case OJAMA_DELTA_HURRICANE:
    case 0x1707:
    case 0x17bc:
    case ELEMENTAL_BURST:
    case DES_CROAKING:
    case DEMISE_KING_OF_ARMAGEDDON:
    case VOLCANIC_ERUPTION:
        return Ov002_CountFittingMonsterSlots(effect) > 0;
    case THE_WINGED_DRAGON_OF_RA:
    case DOUBLE_SNARE:
    case RAIGEKI_BREAK:
    case XYZ_DRAGON_CANNON:
    case 0x167c:
    case ORCA_MEGA_FORTRESS_OF_DARKNESS:
    case GRANMARG_THE_ROCK_MONARCH:
    case 0x190a:
    case 0x1969:
    case 0x1a1e:
    case ICARUS_ATTACK:
    case 0x1aea:
    case 0x1b4c:
        for (i = 0; i < effect->targetCount; i++) {
            int target = Ov002_GetTargetSlot(effect, i);
            u8 slot = (u16)target >> 8;

            if (slot <= LAST_MONSTER_SLOT) {
                return 1;
            }
        }
        break;
    case DRAGONS_GUNFIRE:
        return effect->targets[2] == 2;
    case 0x1526:
    case ARMED_DRAGON_LV5:
        return effect->event != EVENT_END_PHASE;
    case SWARM_OF_SCARABS:
    case NIGHT_ASSAILANT:
    case 0x18bb:
    case 0x1a28:
        return effect->category == 1;
    case 0x158a:
    case MY_BODY_AS_A_SHIELD:
    case SKULL_DESCOVERY_KNIGHT:
    case 0x1774:
        return (effect - 1)->slot <= LAST_MONSTER_SLOT;
    case 0x1615:
        return effect->category == 3;
    case SERIAL_SPELL:
        return Ov002_CanEffectDestroyMonster(effect - 1);
    case 0x1afe: {
        /* The other player's monster slot across from this one. */
        int column = effect->slot % 5;
        int other = 1 - effect->player;

        if (SLOT(other, 4 - column).card.id) {
            return 1;
        }
        break;
    }
    case ROYAL_OPPRESSION:
        if (effect->event != 33) {
            if ((effect - 1)->slot <= LAST_MONSTER_SLOT) {
                return 1;
            }
        }
        return 0;
    case 0x15fd:
    case 0x1935:
    case 0x1b3d:
        break;
    }
    return 0;
}
