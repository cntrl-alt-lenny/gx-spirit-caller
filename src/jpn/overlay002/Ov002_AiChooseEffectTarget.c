#include "../game/ov002_ai.h"
#include "../game/ov002_turn.h"
#include "game/ov002_ai_cards.h"

struct Battle {
    int side[2];
    char pad[20];
    int slot[2];
};
extern struct Battle gOv002_Battle;

extern int Card_IsSpecialSummonOnly(int card);
extern int Ov002_FindFaceUpSpellOrTrap(int player, int cardId);
extern int Ov002_CountOtherFaceUpMonstersWithSameId(int player, int slot);
extern int Ov002_GetSlotAttack(int a, int b);
extern int Ov002_GetSlotDefense(int a, int b);
extern void Ov002_AddTarget(Ov002Effect *effect, int player, int slot);
extern u16 Ov002_GetTargetSlot(Ov002Effect *effect, int index);
extern int Ov002_CountListableCards(int player, int card, int filter);
extern int Ov002_GetFittingSlotsInCurrentMode(Ov002Effect *effect);
extern void Ov002_AiGetMonsterStats(int player, int slot, int *stats);
extern int Ov002_AiGetBestMonsterStat(int viewer, int player, int skipSlot, int useAttack,
        int useDefence);
extern int Ov002_AiPickEquipTarget(Ov002Effect *effect, int player, int exclude, int allowFallback);
extern int Ov002_AiPickMaskedMonsterByStats(int player, u32 mask, int attackOrder,
        int defenceOrder);
extern int Ov002_AiPickStrongestByPosition(int player, u32 mask, int position);
/* This wrapper forwards the slot from Ov002_AiPickMaskedMonsterByStats in r0. */
extern int Ov002_AiPickFittingMonsterExcept(Ov002Effect *effect, int player, int attackOrder,
        int defenceOrder, int skipSlot);
extern int Ov002_AiPickSlotByScore(int player, unsigned int mask, Ov002AiScore scoreSlot);
extern int Ov002_AiPickPriorityOrStrongSlot(int player, u32 mask, int excludeConditional);
extern int Ov002_AiPickWeakNonPrioritySlot(int player, u32 mask);
extern int Ov002_AiChooseRandomFittingTarget(Ov002Effect *effect, int player);
extern int Ov002_AiScoreFaceDownFlipMonster(int player, int slotIndex);
extern int Ov002_AiScoreFaceUpFlipMonster(int player, int slot);
/* These scoring callbacks receive the player and slot from Ov002_AiPickSlotByScore. */
extern int Ov002_AiScoreByBaseAttack(int player, int slotIndex);
extern int Ov002_AiScoreSlotWithoutFlag8(int player, int slotIndex);
extern int Ov002_AiCountMachineDuplicationChoices(int player, int slotIndex);
extern int Ov002_AiScoreByStandbyCost(int player, int slotIndex);
extern int Ov002_AiScoreDefenseMinusAttack(int player, int slotIndex);
extern int Ov002_AiScoreAttackAgainst2000(int player, int slotIndex);

/* Equip effects can pass Legendary Sword as a shared targeting policy. */
int Ov002_AiChooseEffectTarget(Ov002Effect *effect, Ov002Effect *previous, int policy) {
    int slot, side, otherOffset, j;
    u32 mask = Ov002_GetFittingSlotsInCurrentMode(effect);

    if (!mask) {
        return 1;
    }
    AI_STATE.player = effect->player ^ effect->swapPlayer;
    switch (policy) {
    case SPELLBINDING_CIRCLE:
    case SHADOW_SPELL:
    case SNAKE_FANG:
    case NIGHTMARE_WHEEL:
    case BARK_OF_DARK_RULER:
    case SHRINK:
    case COMPULSORY_EVACUATION_DEVICE:
        if (gOv002_Battle.side[0] == 1 - effect->player) {
            if (mask & (1u << (gOv002_Battle.slot[0] + (gOv002_Battle.side[0]) * AI_MASK_SHIFT))) {
                Ov002_AddTarget(effect, gOv002_Battle.side[0], gOv002_Battle.slot[0]);
                return 1;
            }
        } else {
            if (mask & (1u << (gOv002_Battle.slot[1] + (gOv002_Battle.side[1]) * AI_MASK_SHIFT))) {
                Ov002_AddTarget(effect, gOv002_Battle.side[1], gOv002_Battle.slot[1]);
                return 1;
            }
        }
        break;
    case MAGICAL_HATS:
    case MONSTER_RECOVERY:
        if (mask & (1u << (gOv002_Battle.slot[1] + (gOv002_Battle.side[1]) * AI_MASK_SHIFT))) {
            Ov002_AddTarget(effect, effect->player, gOv002_Battle.slot[1]);
            return 1;
        }
        break;
    case LEGENDARY_SWORD:
    case ARCHFIEND_OF_GILFER:
    case 0x13e9:
    case FLINT:
        side = effect->player;
        switch (effect->id) {
        case MEGAMORPH:
            if (DUEL.players[side & 1].lifePoints > DUEL.players[(1 - side) & 1].lifePoints) {
                side = 1 - side;
            }
            break;
        case GERM_INFECTION:
        case PARALYZING_POTION:
        case ARCHFIEND_OF_GILFER:
        case 0x13e9:
        case 0x13ea:
        case MASK_OF_THE_ACCURSED:
        case EKIBYO_DRAKMORD:
        case FLINT:
        case NITRO_UNIT:
            side = 1 - side;
            break;
        case HERO_RING:
            if (gOv002_Battle.side[1] == side && (mask & (1u << (gOv002_Battle.slot[1] +
                    (gOv002_Battle.side[1]) * AI_MASK_SHIFT)))) {
                Ov002_AddTarget(effect, side, gOv002_Battle.slot[1]);
                return 1;
            }
            break;
        case CHTHONIAN_ALLIANCE:
            slot = Ov002_AiPickSlotByScore(side, mask, Ov002_CountOtherFaceUpMonstersWithSameId);
            if (slot >= 0) {
                Ov002_AddTarget(effect, side, slot);
                return 1;
            }
            break;
        }
        slot = Ov002_AiPickEquipTarget(effect, side, -1, 1);
        if (slot >= 0) {
            Ov002_AddTarget(effect, side, slot);
            return 1;
        }
        side = 1 - side;
        slot = Ov002_AiPickEquipTarget(effect, side, -1, 1);
        if (slot >= 0) {
            Ov002_AddTarget(effect, side, slot);
            return 1;
        }
        break;
    case MYSTICAL_SPACE_TYPHOON:
        if ((TURN.turnPlayer != effect->player && TURN.phase == END_PHASE) ||
                (TURN.turnPlayer == effect->player && (u32)TURN.phase <= STANDBY_PHASE)) {
            slot = Ov002_FindFaceUpSpellOrTrap(effect->player, MIRAGE_OF_NIGHTMARE);
            if (slot >= 0) {
                Ov002_AddTarget(effect, effect->player, slot);
                return 1;
            }
        }
        /* fall through */
    case REAPER_OF_THE_CARDS:
    case CRASS_CLOWN:
    case DREAM_CLOWN:
    case TRAP_MASTER:
    case ARMED_NINJA:
    case DRAGON_SEEKER:
    case MAN_EATER_BUG:
    case ACID_TRAP_HOLE:
    case BARREL_DRAGON:
    case HANNIBAL_NECROMANCER:
    case CYBER_RAIDER:
    case REMOVE_TRAP:
    case DE_SPELL:
    case TRIBUTE_TO_THE_DOOMED:
    case MICHIZURE:
    case GUST:
    case DRIVING_SNOW:
    case DUST_TORNADO:
    case THE_WINGED_DRAGON_OF_RA:
    case THOUSAND_KNIVES:
    case SPIRITUALISM:
    case DOUBLE_SNARE:
    case EXILED_FORCE:
    case STAMPING_DESTRUCTION:
    case SWARM_OF_SCARABS:
    case SWARM_OF_LOCUSTS:
    case NEWDORIA:
    case RAIGEKI_BREAK:
    case XY_DRAGON_CANNON:
    case XYZ_DRAGON_CANNON:
    case XZ_TANK_CANNON:
    case YZ_TANK_DRAGON:
    case BREAKER_THE_MAGICAL_WARRIOR:
    case CLIFF_THE_TRAP_REMOVER:
    case 0x164b:
    case SOUL_TAKER:
    case DESTRUCTION_RING:
    case BLOWBACK_DRAGON:
    case ZABORG_THE_THUNDER_MONARCH:
    case NIGHT_ASSAILANT:
    case ARMED_DRAGON_LV5:
    case 0x18bb:
    case 0x18f8:
    case 0x1962:
    case DARK_WORLD_LIGHTNING:
    case 0x19f3:
    case 0x19f4:
    case 0x1a09:
    case 0x1a1e:
    case 0x1a9a:
        slot = Ov002_AiPickPriorityOrStrongSlot(1 - effect->player, mask, 1);
        if (slot >= 0) {
            Ov002_AddTarget(effect, 1 - effect->player, slot);
            return 1;
        }
        slot = Ov002_AiPickWeakNonPrioritySlot(effect->player, mask);
        if (slot >= 0) {
            Ov002_AddTarget(effect, effect->player, slot);
            return 1;
        }
        break;
    case HANE_HANE:
    case 0x1227:
    case RELINQUISHED:
    case THOUSAND_EYES_RESTRICT:
    case CHANGE_OF_HEART:
    case SNATCH_STEAL:
    case ELECTROMAGNETIC_BAGWORM:
    case DARK_NECROFEAR:
    case DARK_CORE:
    case DARK_SCORPION_CHICK_THE_YELLOW:
    case DARK_SCORPION_GORG_THE_STRONG:
    case 0x16ab:
    case 0x16ba:
    case BLACK_LUSTER_SOLDIER_ENVOY_OF_THE_BEGINNING:
    case ABYSS_SOLDIER:
    case BACK_TO_SQUARE_ONE:
    case 0x186e:
    case 0x18ba:
    case 0x18c6:
    case KARMA_CUT:
    case 0x1a6d:
        slot = Ov002_AiPickPriorityOrStrongSlot(1 - effect->player, mask, 0);
        if (slot >= 0) {
            Ov002_AddTarget(effect, 1 - effect->player, slot);
            return 1;
        }
        slot = Ov002_AiPickWeakNonPrioritySlot(effect->player, mask);
        if (slot >= 0) {
            Ov002_AddTarget(effect, effect->player, slot);
            return 1;
        }
        break;
    case BOOK_OF_TAIYOU:
        slot = Ov002_AiPickSlotByScore(effect->player, mask, Ov002_AiScoreFaceDownFlipMonster);
        if (slot >= 0) {
            Ov002_AddTarget(effect, effect->player, slot);
            return 1;
        }
        break;
    case WEAPON_CHANGE:
        slot = Ov002_AiPickSlotByScore(effect->player, mask, Ov002_AiScoreDefenseMinusAttack);
        if (slot >= 0) {
            Ov002_AddTarget(effect, effect->player, slot);
            return 1;
        }
        break;
    case 0x1690:
        if (TURN.turnPlayer != effect->player && (mask & (1u << (effect->slot + (effect->player) *
                AI_MASK_SHIFT)))) {
            Ov002_AddTarget(effect, effect->player, effect->slot);
            return 1;
        }
        slot = Ov002_AiPickFittingMonsterExcept(effect, effect->player, 1, 1, -1);
        if (slot >= 0) {
            Ov002_AddTarget(effect, effect->player, slot);
            return 1;
        }
        break;
    case 0x1280:
    case INVITATION_TO_A_DARK_SLEEP:
    case RIRYOKU:
    case SOUL_EXCHANGE:
    case 0x1485:
    case 0x1487:
    case 0x15f5:
    case ORDER_TO_CHARGE:
    case ORDER_TO_SMASH:
        side = 1 - effect->player;
        slot = Ov002_AiPickFittingMonsterExcept(effect, side, 1, 1, -1);
        if (slot < 0) {
            side = 1 - side;
            slot = Ov002_AiPickFittingMonsterExcept(effect, side, -1, -1, -1);
        }
        if (slot >= 0) {
            Ov002_AddTarget(effect, side, slot);
            return 1;
        }
        break;
    case 0x14b9:
    case APPRENTICE_MAGICIAN:
    case PITCH_BLACK_POWER_STONE:
    case TAUNT:
    case OVERPOWERING_EYE:
    case H_HEATED_HEART:
    case COMMON_SOUL:
        side = effect->player;
        slot = Ov002_AiPickFittingMonsterExcept(effect, side, 1, 1, -1);
        if (slot < 0) {
            side = 1 - side;
            slot = Ov002_AiPickFittingMonsterExcept(effect, side, -1, -1, -1);
        }
        if (slot >= 0) {
            Ov002_AddTarget(effect, side, slot);
            return 1;
        }
        break;
    case COVERING_FIRE:
    case OJAMUSCLE:
        slot = Ov002_AiPickFittingMonsterExcept(effect, effect->player, 1, 0, -1);
        if (slot >= 0) {
            Ov002_AddTarget(effect, effect->player, slot);
            return 1;
        }
        break;
    case STAUNCH_DEFENDER:
        slot = Ov002_AiPickStrongestByPosition(effect->player, mask, -1);
        if (slot >= 0) {
            Ov002_AddTarget(effect, effect->player, slot);
            return 1;
        }
        break;
    case BEAST_SOUL_SWAP: {
        int i;
        u32 filtered = 0;
        for (i = 0; i <= FIELD_SLOT; i++) {
            if (mask & (1u << (i + (effect->player) * AI_MASK_SHIFT))) {
                if (((DUEL.players[effect->player & 1].slots[i].flags >> 22) & 1) +
                        ((DUEL.players[effect->player & 1].slots[i].flags >> 23) & 1) &&
                        !Card_IsSpecialSummonOnly(DUEL.players[effect->player &
                        1].slots[i].card.id)) {
                    filtered |= 1u << (i + effect->player * AI_MASK_SHIFT);
                }
            }
        }
        slot = Ov002_AiPickMaskedMonsterByStats(effect->player, filtered, 1, 0);
        if (slot < 0) {
            slot = Ov002_AiPickMaskedMonsterByStats(effect->player, mask, 1, 0);
        }
        if (slot >= 0) {
            Ov002_AddTarget(effect, effect->player, slot);
            return 1;
        }
        break;
    }
    case COPYCAT:
    case MISFORTUNE:
    case EDGE_HAMMER:
        slot = Ov002_AiPickSlotByScore(1 - effect->player, mask, Ov002_AiScoreByBaseAttack);
        if (slot >= 0) {
            Ov002_AddTarget(effect, 1 - effect->player, slot);
            return 1;
        }
        break;
    case 0x190e:
        slot = Ov002_AiPickSlotByScore(effect->player, mask, Ov002_AiScoreAttackAgainst2000);
        if (slot >= 0) {
            Ov002_AddTarget(effect, effect->player, slot);
            return 1;
        }
        slot = Ov002_AiPickSlotByScore(1 - effect->player, mask, Ov002_AiScoreAttackAgainst2000);
        if (slot >= 0) {
            Ov002_AddTarget(effect, 1 - effect->player, slot);
            return 1;
        }
        break;
    case REINFORCEMENTS:
    case CASTLE_WALLS:
    case RUSH_RECKLESSLY:
    case THE_RELIABLE_GUARDIAN:
    case DEAL_OF_PHANTOM:
    case ENERGY_DRAIN:
    case RISING_ENERGY:
    case D_CHAIN:
        slot = gOv002_Battle.side[0] == effect->player ? gOv002_Battle.slot[0] :
                gOv002_Battle.slot[1];
        if (mask & (1u << (slot + (effect->player) * AI_MASK_SHIFT))) {
            Ov002_AddTarget(effect, effect->player, slot);
            return 1;
        }
        return Ov002_AiChooseRandomFittingTarget(effect, effect->player);
    case STOP_DEFENSE:
    case BLOCK_ATTACK:
    case ENEMY_CONTROLLER:
    case SPARK_BLASTER:
    case 0x1913: {
        int info[AI_STAT_WORDS];
        int i, offset;
        int best = 0;
        for (i = 0, offset = 0; i < MONSTER_SLOTS; i++, offset += sizeof(Ov002Slot)) {
            if (((Ov002CardWord *)(offset + (char *)&DUEL.players[effect->player & 1] +
                    0x30))->id && !*(u16 *)(offset + (char *)&DUEL.players[effect->player & 1] +
                    0x36) && best <= Ov002_GetSlotAttack(effect->player, i)) {
                best = Ov002_GetSlotAttack(effect->player, i);
            }
        }
        if (!best) {
            best = Ov002_AiGetBestMonsterStat(effect->player, effect->player, -1, 1, 0);
        }
        for (j = 0, otherOffset = 0; j < 5; j++, otherOffset += sizeof(Ov002Slot)) {
            if (mask & (1u << (j + (1 - effect->player) * AI_MASK_SHIFT))) {
                Ov002_AiGetMonsterStats(1 - effect->player, j, info);
                if (!*(u16 *)((char *)&DUEL.players[(1 - effect->player) & 1] + otherOffset +
                        0x36)) {
                    if (info[AI_STAT_ATTACK] >= best && info[AI_STAT_DEFENCE] < best) {
                        Ov002_AddTarget(effect, 1 - effect->player, j);
                        return 1;
                    }
                } else if (info[AI_STAT_DEFENCE] >= best && info[AI_STAT_ATTACK] < best) {
                    Ov002_AddTarget(effect, 1 - effect->player, j);
                    return 1;
                }
            }
        }
        break;
    }
    case DE_FUSION:
        if (TURN.turnPlayer == effect->player) {
            return Ov002_AiChooseRandomFittingTarget(effect, effect->player);
        }
        break;
    case DARKNESS_APPROACHES:
    case COLLECTED_POWER:
        return Ov002_AiChooseRandomFittingTarget(effect, effect->player);
    case RING_OF_DESTRUCTION:
    case MAKIU:
        side = 1 - effect->player;
        slot = Ov002_AiPickFittingMonsterExcept(effect, side, 1, 0, -1);
        if (slot < 0) {
            side = 1 - side;
            slot = Ov002_AiPickFittingMonsterExcept(effect, side, 1, 0, -1);
        }
        if (slot >= 0) {
            Ov002_AddTarget(effect, side, slot);
            return 1;
        }
        break;
    case DARK_SPIRIT_OF_THE_SILENT:
        slot = Ov002_AiPickFittingMonsterExcept(effect, 1 - effect->player, -1, 1, -1);
        if (slot >= 0) {
            Ov002_AddTarget(effect, 1 - effect->player, slot);
            return 1;
        }
        break;
    case INTERDIMENSIONAL_MATTER_TRANSPORTER:
        if (previous && previous->player != effect->player) {
            int i;
            for (i = 0; i < previous->targetCount; i++) {
                int pair = Ov002_GetTargetSlot(previous, i);
                side = (u8)pair;
                slot = (u8)((u16)pair >> 8);
                if (side == effect->player && slot <= 4 && (mask & (1u << (slot + (side) *
                        AI_MASK_SHIFT)))) {
                    Ov002_AddTarget(effect, side, slot);
                    return 1;
                }
            }
        }
        break;
    case MACHINE_DUPLICATION:
        slot = Ov002_AiPickSlotByScore(effect->player, mask,
                Ov002_AiCountMachineDuplicationChoices);
        if (slot >= 0) {
            Ov002_AddTarget(effect, effect->player, slot);
            return 1;
        }
        break;
    case ASSAULT_ON_GHQ:
        slot = Ov002_AiPickSlotByScore(effect->player, mask, Ov002_AiScoreFaceUpFlipMonster);
        if (slot >= 0) {
            Ov002_AddTarget(effect, effect->player, slot);
            return 1;
        }
        break;
    case THE_LEAGUE_OF_UNIFORM_NOMENCLATURE: {
        for (j = 0; j < 5; j++) {
            if ((mask & (1u << (j + (effect->player) * AI_MASK_SHIFT))) &&
                    Ov002_CountListableCards(effect->player, effect->id,
                    DUEL.players[effect->player & 1].slots[j].card.id)) {
                Ov002_AddTarget(effect, effect->player, j);
                return 1;
            }
        }
        break;
    }
    case WILD_NATURE_S_RELEASE: {
        int i;
        for (i = 0; i < MONSTER_SLOTS; i++) {
            if ((mask & (1u << (i + (effect->player) * AI_MASK_SHIFT))) &&
                    (u32)AI_STATE.attackScores[i] > 1 && Ov002_GetSlotDefense(effect->player, i)) {
                Ov002_AddTarget(effect, effect->player, i);
                return 1;
            }
        }
        break;
    }
    case RARE_METALMORPH:
        if (previous && previous->targetCount == 1 && (u8)((u16)(int)Ov002_GetTargetSlot(previous,
                0) >> 8) <= 10u) {
            int pair = Ov002_GetTargetSlot(previous, 0);
            side = (u8)pair;
            slot = (u8)((u16)pair >> 8);
            if (mask & (1u << (slot + (side) * AI_MASK_SHIFT))) {
                Ov002_AddTarget(effect, side, slot);
                return 1;
            }
        }
        return Ov002_AiChooseRandomFittingTarget(effect, effect->player);
    case READY_FOR_INTERCEPTING:
    case BOOK_OF_MOON:
        if (previous && previous->targetCount == 1 && (u8)((u16)(int)Ov002_GetTargetSlot(previous,
                0) >> 8) <= 10u) {
            int pair = Ov002_GetTargetSlot(previous, 0);
            side = (u8)pair;
            slot = (u8)((u16)pair >> 8);
            if (mask & (1u << (slot + (side) * AI_MASK_SHIFT))) {
                Ov002_AddTarget(effect, side, slot);
                return 1;
            }
        }
        if ((effect->event == 18 || effect->event == 19) && gOv002_Battle.side[0] == 1 -
                effect->player) {
            if (mask & (1u << (gOv002_Battle.slot[0] + (gOv002_Battle.side[0]) * AI_MASK_SHIFT))) {
                Ov002_AddTarget(effect, gOv002_Battle.side[0], gOv002_Battle.slot[0]);
                return 1;
            }
        }
        /* fall through */
    case TSUKUYOMI:
    case 0x172a:
    case 0x178e:
        slot = Ov002_AiPickSlotByScore(effect->player, mask, Ov002_AiScoreFaceUpFlipMonster);
        if (slot >= 0) {
            Ov002_AddTarget(effect, effect->player, slot);
            return 1;
        }
        slot = Ov002_AiPickMaskedMonsterByStats(1 - effect->player, mask, 1, 0);
        if (slot >= 0) {
            Ov002_AddTarget(effect, 1 - effect->player, slot);
            return 1;
        }
        break;
    case 0x158e:
    case 0x18f0:
        slot = Ov002_AiPickSlotByScore(1 - effect->player, mask, Ov002_AiScoreSlotWithoutFlag8);
        if (slot >= 0) {
            Ov002_AddTarget(effect, 1 - effect->player, slot);
            return 1;
        }
        break;
    case BATTLE_SCARRED:
        slot = Ov002_AiPickSlotByScore(effect->player, mask, Ov002_AiScoreByStandbyCost);
        if (slot >= 0) {
            Ov002_AddTarget(effect, effect->player, slot);
            return 1;
        }
        break;
    }
    return Ov002_AiChooseRandomFittingTarget(effect, 1 - (effect->player ^ effect->swapPlayer));
}
