#include "game/ov002_decision_cards.h"
#include "../game/ov002_battle.h"
#include "../game/ov002_chain.h"
#include "../game/ov002_turn.h"

/* Bits of the result: who loses Life Points. */
enum { OWN_SIDE = 1, OTHER_SIDE = 2, BOTH_SIDES = OWN_SIDE | OTHER_SIDE };

extern int Ov002_CountActiveCardsOf(int player, int id, int except);
extern u32 Card_GetType(int id);
extern int Ov002_GetSlotEffectValue(int player, int slot, int effectId);
extern u16 Ov002_GetTargetSlot(Ov002Effect *effect, int index);
extern void Ov002_ComputeEffectLifePointChanges(Ov002Effect *self, int *out);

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
    case 0x10fe:
    case 0x10ff:
    case 0x1100:
    case 0x1190:
    case CANNON_SOLDIER:
    case 0x11bc:
    case REFLECT_BOUNDER:
    case 0x12e9:
    case 0x1301:
    case 0x1307:
    case GIANT_GERM:
    case 0x1355:
    case ATTACK_AND_RECEIVE:
    case 0x135c:
    case WOODLAND_SPRITE:
    case MAGIC_CYLINDER:
    case 0x1435:
    case 0x144b:
    case 0x144e:
    case 0x144f:
    case 0x1460:
    case 0x1491:
    case 0x14aa:
    case BLAST_HELD_BY_A_TRIBUTE:
    case 0x1520:
    case 0x1525:
    case 0x1565:
    case 0x1586:
    case 0x158c:
    case 0x15f4:
    case 0x161d:
    case 0x1627:
    case 0x1637:
    case SHINATO_KING_OF_A_HIGHER_PLANE:
    case INFERNO:
    case 0x16d7:
    case 0x16dc:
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
    case 0x1804:
    case 0x1855:
    case 0x188b:
    case 0x18b6:
    case 0x18b7:
    case ELEMENTAL_HERO_FLAME_WINGMAN:
    case 0x18d6:
    case ROCK_BOMBARDMENT:
    case TOKEN_FEASTEVIL:
    case WINGED_KURIBOH_LV10:
    case 0x191d:
    case 0x1926:
    case SPIRITUAL_FIRE_ART_KURENAI:
    case 0x192c:
    case 0x193b:
    case ELEMENTAL_HERO_SHINING_FLARE_WINGMAN:
    case 0x194a:
    case 0x198b:
    case HAMON_LORD_OF_STRIKING_THUNDER:
    case 0x19bb:
    case 0x19ce:
    case 0x19cf:
    case 0x19de:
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
    case 0x16cc:
    case 0x172f:
    case BACKFIRE:
    case POISON_FANGS:
    case 0x18d0:
    case NITRO_UNIT:
    case 0x19b0:
    case CYBER_SUMMON_BLASTER:
    case D_CHAIN:
    case 0x1aba:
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
    case 0x1421:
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
    case 0x1101:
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
    case 0x10f8:
    case MASK_OF_DISPEL:
    case MASK_OF_THE_ACCURSED:
    case 0x141f:
    case 0x15e7:
    case GRANADORA:
    case 0x1666:
    case 0x16fe:
    case 0x174e:
    case 0x1761:
    case 0x1802:
    case 0x1869:
    case 0x18d7:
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
    case 0x10f9:
    case 0x10fa:
    case 0x10fb:
    case 0x10fc:
    case SKULL_MARK_LADYBUG:
    case 0x12e8:
    case NIMBLE_MOMONGA:
    case NUMINOUS_HEALER:
    case 0x137a:
    case ENCHANTED_JAVELIN:
    case SEBEK_S_BLESSING:
    case 0x1450:
    case DANCING_FAIRY:
    case 0x1454:
    case 0x1455:
    case 0x1459:
    case EMERGENCY_PROVISIONS:
    case ZOLGA:
    case NUTRIENT_Z:
    case 0x1635:
    case 0x1665:
    case ALTAR_FOR_TRIBUTE:
    case 0x170b:
    case 0x170f:
    case 0x1757:
    case 0x175a:
    case DRAINING_SHIELD:
    case 0x1792:
    case 0x1793:
    case ELEMENTAL_HERO_STEAM_HEALER:
    case 0x19cd:
    case OPTION_HUNTER:
    case 0x1a14:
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
    case 0x137b:
    case SOLEMN_WISHES:
    case SPRING_OF_REBIRTH:
    case 0x1467:
    case LIFE_ABSORBING_MACHINE:
    case CESTUS_OF_DAGLA:
    case SOUL_ABSORPTION:
    case BLESSINGS_OF_THE_NILE:
    case 0x17a5:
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
    case 0x131f:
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
