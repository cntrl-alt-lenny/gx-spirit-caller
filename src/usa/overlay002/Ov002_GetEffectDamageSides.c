#include "game/ov002_effect_cards.h"
#include "game/ov002_decision_cards.h"
#include "../game/ov002_battle.h"
#include "../game/ov002_chain.h"
#include "../game/ov002_turn.h"
#include "../game/ov002_costs.h"
#include "../game/ov002_field_counts.h"
#include "../game/ov002_slot_effects.h"

/* Bits of the result: who loses Life Points. */
enum { OWN_SIDE = 1, OTHER_SIDE = 2, BOTH_SIDES = OWN_SIDE | OTHER_SIDE };

extern u32 Card_GetType(int id);

/* Which sides the effect would damage, as seen from the effect's player. The cards that give Life
 * Points count only where Bad Reaction to Simochi on the other side turns the gain into damage. */
int Ov002_GetEffectDamageSides(Ov002Effect *effect) {
    int reversedGains = 0;

    int result;
    int ownChange, otherChange, damagedPlayer, owner;
    if (Ov002_CountActiveCardsOf(effect->player, BAD_REACTION_TO_SIMOCHI, -1)) {
        reversedGains |= OTHER_SIDE;
    }
    if (Ov002_CountActiveCardsOf(1 - effect->player, BAD_REACTION_TO_SIMOCHI, -1)) {
        reversedGains |= OWN_SIDE;
    }
    switch (effect->id) {
    case CATAPULT_TURTLE:
    case PRINCESS_OF_TSURUGI:
    case SPARKS:
    case HINOTAMA:
    case FINAL_FLAME:
    case OOKAZI:
    case 0x1190:
    case CANNON_SOLDIER:
    case 0x11bc:
    case REFLECT_BOUNDER:
    case RAIMEI:
    case JUST_DESSERTS:
    case RESTRUCTER_REVOLUTION:
    case GIANT_GERM:
    case MINOR_GOBLIN_OFFICIAL:
    case ATTACK_AND_RECEIVE:
    case CEASEFIRE:
    case WOODLAND_SPRITE:
    case MAGIC_CYLINDER:
    case 0x1435:
    case AMAZON_ARCHER:
    case 0x144e:
    case 0x144f:
    case METEOR_OF_DESTRUCTION:
    case GRAVEROBBER_S_RETRIBUTION:
    case ENCHANTED_ARROW:
    case BLAST_HELD_BY_A_TRIBUTE:
    case 0x1520:
    case 0x1525:
    case TOON_CANNON_SOLDIER:
    case 0x1586:
    case 0x158c:
    case SECRET_BARREL:
    case DES_KOALA:
    case MASS_DRIVER:
    case BOWGANIAN:
    case SHINATO_KING_OF_A_HIGHER_PLANE:
    case INFERNO:
    case THUNDER_CRASH:
    case BLASTING_THE_RUINS:
    case CHAOS_EMPEROR_DRAGON_ENVOY_OF_THE_END:
    case 0x1702:
    case 0x173f:
    case 0x174a:
    case 0x174b:
    case 0x1756:
    case SOLAR_RAY:
    case MARSHMALLON:
    case 0x1794:
    case 0x179b:
    case 0x17c7:
    case 0x17c8:
    case 0x17e1:
    case INFERNO_FIRE_BLAST:
    case CEMETARY_BOMB:
    case 0x1855:
    case D_D_DYNAMITE:
    case 0x18b6:
    case 0x18b7:
    case ELEMENTAL_HERO_FLAME_WINGMAN:
    case 0x18d6:
    case ROCK_BOMBARDMENT:
    case TOKEN_FEASTEVIL:
    case WINGED_KURIBOH_LV10:
    case EBON_MAGICIAN_CURRAN:
    case FIRE_DARTS:
    case SPIRITUAL_FIRE_ART_KURENAI:
    case MAGICAL_EXPLOSION:
    case 0x193b:
    case ELEMENTAL_HERO_SHINING_FLARE_WINGMAN:
    case 0x194a:
    case CLAY_CHARGE:
    case HAMON_LORD_OF_STRIKING_THUNDER:
    case 0x19bb:
    case 0x19ce:
    case 0x19cf:
    case FULL_SALVO:
    case 0x19f0:
    case MISFORTUNE:
    case GRAND_CONVERGENCE:
    case SUPER_CONDUCTOR_TYRANNO:
    case ANCIENT_GEAR_EXPLOSIVE:
    case 0x1acc:
    case BLAST_ASMODIAN:
    case LINEAR_ACCELERATOR_CANNON:
    case CHAIN_STRIKE:
    case CHAIN_DETONATION:
    case EDGE_HAMMER:
    case 0x1b2d:
    case 0x1b4f:
    case 0x1b5d:
    case MASKED_CHOPPER:
        return OTHER_SIDE;
    case BLACK_PENDANT:
    case NIGHTMARE_WHEEL:
    case COFFIN_SELLER:
    case WAVE_MOTION_CANNON:
    case FUHMA_SHURIKEN:
    case 0x172f:
    case BACKFIRE:
    case POISON_FANGS:
    case 0x18d0:
    case NITRO_UNIT:
    case CYCLONE_BOOMERANG:
    case CYBER_SUMMON_BLASTER:
    case D_CHAIN:
    case ANCIENT_GEAR_TANK:
        if (effect->category != 0) {
            return OTHER_SIDE;
        }
        break;
    case MAGICAL_BLAST:
        if (effect->category == 0) {
            return OTHER_SIDE;
        }
        break;
    case STEALTH_BIRD:
        if (effect->category == 1) {
            return OTHER_SIDE;
        }
        break;
    case 0x11cf:
    case JIGEN_BAKUDAN:
        if (effect->event == EVENT_STANDBY) {
            return OTHER_SIDE;
        }
        break;
    case TYPE_ZERO_MAGIC_CRUSHER:
        if (effect->targets[0] != 0) {
            return OTHER_SIDE;
        }
        break;
    case 0x19d3:
    case CYBERDARK_KEEL:
    case 0x1b51:
        if (effect->event == EVENT_DESTROYED) {
            return OTHER_SIDE;
        }
        break;
    case DRAGONS_GUNFIRE:
        if (effect->targets[2] == 1) {
            return OTHER_SIDE;
        }
        break;
    case 0x190a:
        if (effect->category != 2 && Card_GetType(effect->value) == CARD_TYPE_SPELL) {
            return OTHER_SIDE;
        }
        break;
    case AMEBA:
    case LAVA_GOLEM:
        return OWN_SIDE;
    case PARASITE_PARACIDE:
        if (effect->category != 1) {
            return OWN_SIDE;
        }
        break;
    case FALLING_DOWN:
        if (effect->category == 1) {
            return OWN_SIDE;
        }
        break;
    case TREMENDOUS_FIRE:
    case RING_OF_DESTRUCTION:
    case DESTRUCTION_RING:
    case OXYGEDDON:
    case CHTHONIAN_BLAST:
    case 0x1a40:
    case 0x1b19:
        return BOTH_SIDES;
    case DARK_SNAKE_SYNDROME:
        if (effect->category != 0) {
            return BOTH_SIDES;
        }
        break;
    case ECTOPLASMER:
        return effect->player != TURN.turnPlayer ? OWN_SIDE : OTHER_SIDE;
    case STAMPING_DESTRUCTION:
        return (u8)Ov002_GetTargetSlot(effect, 0) == effect->player ? OWN_SIDE : OTHER_SIDE;
    case TOWER_OF_BABEL:
        damagedPlayer = Ov002_GetSlotEffectValue(effect->player, effect->slot, effect->id);
        if (damagedPlayer == effect->player) {
            return OWN_SIDE;
        }
        if (effect->player == 1 - damagedPlayer) {
            return OTHER_SIDE;
        }
        break;
    case MOOYAN_CURRY:
    case MASK_OF_DISPEL:
    case MASK_OF_THE_ACCURSED:
    case RAIN_OF_MERCY:
    case POISON_OF_THE_OLD_MAN:
    case GRANADORA:
    case 0x1666:
    case 0x16fe:
    case 0x174e:
    case GOBLIN_THIEF:
    case GREED:
    case 0x1869:
    case KOZAKY_S_SELF_DESTRUCT_BUTTON:
    case 0x1914:
    case 0x1aad: {
        int changes[2];
        result = 0;
        Ov002_ComputeEffectLifePointChanges(effect, changes);
        owner = effect->player;
        ownChange = changes[owner];
        if (ownChange < 0) {
            result |= OWN_SIDE;
        }
        otherChange = changes[1 - owner];
        if (otherChange < 0) {
            result |= OTHER_SIDE;
        }
        if (ownChange > 0) {
            result |= reversedGains & OWN_SIDE;
        }
        if (otherChange > 0) {
            result |= reversedGains & OTHER_SIDE;
        }
        return result;
    }
    case MYSTERIOUS_PUPPETEER:
    case RED_MEDICINE:
    case GOBLIN_S_SECRET_REMEDY:
    case SOUL_OF_THE_PURE:
    case DIAN_KETO_THE_CURE_MASTER:
    case SKULL_MARK_LADYBUG:
    case BLUE_MEDICINE:
    case NIMBLE_MOMONGA:
    case NUMINOUS_HEALER:
    case GIFT_OF_THE_MYSTICAL_ELF:
    case ENCHANTED_JAVELIN:
    case SEBEK_S_BLESSING:
    case 0x1450:
    case DANCING_FAIRY:
    case 0x1454:
    case 0x1455:
    case MARIE_THE_FALLEN_ONE:
    case EMERGENCY_PROVISIONS:
    case ZOLGA:
    case NUTRIENT_Z:
    case THE_SPELL_ABSORBING_LIFE:
    case TOKEN_THANKSGIVING:
    case ALTAR_FOR_TRIBUTE:
    case 0x170b:
    case GRYPHONS_FEATHER_DUSTER:
    case WHITE_MAGICIAN_PIKERU:
    case MYSTIK_WOK:
    case DRAINING_SHIELD:
    case 0x1792:
    case 0x1793:
    case ELEMENTAL_HERO_STEAM_HEALER:
    case 0x19cd:
    case OPTION_HUNTER:
    case ELEMENTAL_RECHARGE:
    case 0x1a23:
    case 0x1a71:
    case SURVIVAL_INSTINCT:
    case CHAIN_HEALING:
        return reversedGains & OWN_SIDE;
    case 0x1174:
        if (effect->category == 1) {
            return reversedGains & OWN_SIDE;
        }
        break;
    case 0x1370:
        if (effect->event == EVENT_STANDBY) {
            return reversedGains & OWN_SIDE;
        }
        break;
    case THE_EYE_OF_TRUTH:
    case SOLEMN_WISHES:
    case SPRING_OF_REBIRTH:
    case DARK_MAGICIAN_S_TOME_OF_BLACK_MAGIC:
    case LIFE_ABSORBING_MACHINE:
    case CESTUS_OF_DAGLA:
    case SOUL_ABSORPTION:
    case BLESSINGS_OF_THE_NILE:
    case CARD_7:
        if (effect->category != 0) {
            return reversedGains & OWN_SIDE;
        }
        break;
    case 0x1506:
        if (effect->event != EVENT_END_PHASE) {
            return reversedGains & OWN_SIDE;
        }
        break;
    case 0x11c9:
    case UPSTART_GOBLIN:
    case SOUL_TAKER:
    case 0x16f5:
        return reversedGains & OTHER_SIDE;
    case SNATCH_STEAL:
        if (effect->category != 0) {
            return reversedGains & OTHER_SIDE;
        }
        break;
    case 0x1877:
        if (effect->event == EVENT_STANDBY) {
            return reversedGains & OTHER_SIDE;
        }
        break;
    case 0x1b18:
        return reversedGains;
    case 0x143e:
        return effect->category == 0 ? reversedGains & BOTH_SIDES : OTHER_SIDE;
    case 0x199e:
    case 0x1b14:
    case 0x1b15:
        break;
    }
    return 0;
}
