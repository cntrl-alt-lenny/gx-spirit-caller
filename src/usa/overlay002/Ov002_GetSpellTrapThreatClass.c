#include "game/ov002_decision_cards.h"
#include "../game/ov002_effect_steps.h"
#include "../game/ov002_field_counts.h"

extern int Ov002_CountFittingSpellTrapSlots(Ov002Effect *effect);

/* Sorts an effect by the threat to Spell and Trap Cards, 0 for none. 1 and 2 are the
 * targeted classes, 4 and 6 the broad ones; neither tells how many cards are hit. 2 and 6 are for
 * effects that need not hit the back row, but can do so here. */
int Ov002_GetSpellTrapThreatClass(Ov002Effect *effect) {
    int i;
    int target;
    int event;

    switch (effect->id) {
    case MAGIC_JAMMER:
    case SEVEN_TOOLS_OF_THE_BANDIT:
    case MAGIC_DRAIN:
    case JUDGMENT_OF_ANUBIS:
    case 0x148c:
    case RIRYOKU_FIELD:
    case 0x14c7:
    case TUTAN_MASK:
    case CURSE_OF_ROYAL:
    case 0x158a:
    case SPELL_SHIELD_TYPE_8:
    case DARK_PALADIN:
    case ANTI_SPELL:
    case SPELL_VANISHING:
    case CURSED_SEAL_OF_THE_FORBIDDEN_SPELL:
    case TRAP_JAMMER:
    case ARMOR_BREAK:
    case 0x1774:
    case 0x17c6:
    case HORUS_THE_BLACK_FLAME_DRAGON_LV8:
    case 0x183a:
    case SPELL_STOPPING_STATUTE:
    case ROYAL_SURRENDER:
    case FEATHER_WIND:
    case 0x1a24:
    case 0x1a25:
        return 1;
    case REAPER_OF_THE_CARDS:
    case TRAP_MASTER:
    case ARMED_NINJA:
    case GREENKAPPA:
    case HANNIBAL_NECROMANCER:
    case REMOVE_TRAP:
    case DE_SPELL:
    case MYSTICAL_SPACE_TYPHOON:
    case GUST:
    case DRIVING_SNOW:
    case NOBLEMAN_OF_EXTERMINATION:
    case DUST_TORNADO:
    case STAMPING_DESTRUCTION:
    case SWARM_OF_LOCUSTS:
    case XY_DRAGON_CANNON:
    case 0x15d6:
    case 0x15d7:
    case XZ_TANK_CANNON:
    case BREAKER_THE_MAGICAL_WARRIOR:
    case CLIFF_THE_TRAP_REMOVER:
    case CHIRON_THE_MAGE:
    case CRIMSON_NINJA:
    case 0x1753:
    case MOBIUS_THE_FROST_MONARCH:
    case GRANMARG_THE_ROCK_MONARCH:
    case 0x1962:
    case URIA_LORD_OF_SEARING_FLAMES:
    case 0x19c8:
    case 0x19f3:
    case 0x1a9a:
    case ANCIENT_GEAR_ENGINEER:
    case MYSTICAL_WIND_TYPHOON:
    case 0x1b36:
    case 0x1b37:
    case 0x1b3f:
    case 0x1b57:
        return 1;
    case DOUBLE_SNARE:
    case BLAST_WITH_CHAIN:
    case RAIGEKI_BREAK:
    case XYZ_DRAGON_CANNON:
    case 0x167c:
    case ORCA_MEGA_FORTRESS_OF_DARKNESS:
    case BLOWBACK_DRAGON:
    case 0x190a:
    case 0x1969:
    case DARK_WORLD_LIGHTNING:
    case 0x1a1e:
    case 0x1adf:
    case 0x1aea:
    case 0x1b4c:
        target = Ov002_GetTargetSlot(effect, 0);
        if ((u8)((u16)target >> 8) >= FIRST_BACK_ROW) {
            return 2;
        }
        break;
    case DRAGON_PIPER:
    case WEATHER_REPORT:
    case HARPIES_FEATHER_DUSTER:
    case HEAVY_STORM:
    case 0x131c:
    case MOISTURE_CREATURE:
    case GEARFRIED_THE_IRON_KNIGHT:
    case BURNING_LAND:
    case ENCHANTED_ARROW:
    case A_WINGBEAT_OF_GIANT_DRAGON:
    case CALAMITY_OF_THE_WICKED:
    case DISARMAMENT:
    case GIGANTES:
    case GRYPHONS_FEATHER_DUSTER:
    case DARK_MAGIC_ATTACK:
    case ORDER_TO_SMASH:
    case MALICE_DISPERSION:
    case SPELL_PURIFICATION:
    case SACRED_PHOENIX_OF_NEPHTHYS:
    case 0x18e0:
    case 0x18f8:
    case CYCLONE_BOOMERANG:
    case 0x1a0a:
    case R_RIGHTEOUS_JUSTICE:
    case STRAIGHT_FLUSH:
        return 4;
    case FINAL_DESTINY:
    case 0x15ef:
    case MEGA_TON_MAGICAL_CANNON:
    case OJAMA_DELTA_HURRICANE:
    case 0x1707:
    case THE_LAW_OF_THE_NORMAL:
    case 0x17bc:
    case ELEMENTAL_BURST:
    case DES_CROAKING:
    case DEMISE_KING_OF_ARMAGEDDON:
    case VOLCANIC_ERUPTION:
        if (Ov002_CountFittingSpellTrapSlots(effect)) {
            return 6;
        }
        break;
    case ICARUS_ATTACK:
        for (i = 0; i < effect->targetCount; i++) {
            target = Ov002_GetTargetSlot(effect, i);
            if ((u8)((u16)target >> 8) >= FIRST_BACK_ROW) {
                return 6;
            }
        }
        break;
    case CYBER_RAIDER:
    case ELEMENTAL_HERO_AIRMAN:
        if (effect->targets[2] == 1) {
            return 1;
        }
        break;
    case SOLEMN_JUDGMENT:
    case ROYAL_OPPRESSION:
        event = effect->event;
        switch (event) {
        case 31:
        case 32:
        case 33:
            return 0;
        default:
            return 1;
        }
    case THE_DRAGONS_BEAD:
        return effect->targets[0] == 1;
    case MY_BODY_AS_A_SHIELD:
        /* The link before this one in the chain. */
        return effect[-1].slot >= FIRST_BACK_ROW && effect[-1].slot <= FIELD_SLOT;
    case 0x1a28:
        if (effect->category != 1) {
            return 0;
        }
        if (Ov002_CountSpellsAndTraps(1 - effect->player)) {
            return 6;
        }
        break;
    case 0x1a9f:
        if (effect->category == 1) {
            return 1;
        }
        break;
    case 0x1afe:
        /* The back row slot across the field from this card. */
        if (DUEL.players[(1 - effect->player) & 1].slots[9 - effect->slot % 5].card.id) {
            return 1;
        }
        break;
    case 0x1b3d:
        break;
    }
    return 0;
}
