#include "game/ov002_effect.h"
#include "game/ov002_battle.h"
#include "game/ov002_ai.h"
#include "game/ov002_decision_cards.h"

extern char gOv002_HandCounts[], gOv002_Duel_DeckCount[], gOv002_Duel_BattlePosition[];
extern int Ov002_CountActiveCards(int id);
extern int Ov002_CountMonsters(int player);
extern int Ov002_CountSpellsAndTraps(int player);
extern int Ov002_CountMonstersInHand(int player);
extern int Ov002_CountInHandAtOrAboveLevel(int player, int level);
extern int Ov002_GetSlotAttack(int player, int slot);
extern int Ov002_IsSummonTypeAndAttributeAllowed(int player, int cardId);
extern int Ov002_IsCardEffectNegated(Ov002Effect *self);
extern int Ov002_GetCardListArgument(Ov002Effect *effect);
extern int Ov002_CountListableCards(int player, int card, int filter);
extern int Ov002_GetFittingSlotsInCurrentMode(Ov002Effect *effect);
extern int Ov002_CountFittingSlotsOf(Ov002Effect *effect, int player);
extern void Ov002_AiGetMonsterStats(int player, int slot, int *stats);
extern int Ov002_AiPrefersDiscard(int id, int mode, int includeOptional);
extern int Ov002_AiIsMultipleAttackMonster(int cardId);
extern int Ov002_AiCountEnabledMonstersByTest(int player, int (*test)(int));
extern int Ov002_AiPickEquipTarget(Ov002Effect *effect, int player, int exclude, int allowFallback);
extern int Ov002_AiPickSlotByScore(int player, unsigned int mask, Ov002AiScore scoreSlot);
extern int Ov002_AiScoreDefenseMinusAttack(int player, int slotIndex);
extern int Ov002_AiUsesMagicalBlast(Ov002Effect *effect, int unused);

/* The computer's answer when it may use an effect: 0 is no. It takes all effects not named here. */
int Ov002_AiAnswerEffectPrompt(Ov002Effect *effect) {
    int actingPlayer = effect->player ^ effect->swapPlayer;
    int stats[AI_STAT_WORDS];
    int i;
    int count;
    int attack;
    Ov002Slot *slotEntry;
    char *row;
    int opponent;

    AI_STATE.player = actingPlayer;
    switch (effect->id) {
    case AXE_OF_DESPAIR:
        return Ov002_CountMonsters(actingPlayer) > 1;
    case LITTLE_WINGUARD:
        return *(u16 *)(gOv002_Duel_BattlePosition + PLAYER_OFFSET(effect->player) +
                SLOT_OFFSET(effect->slot)) == 0;
    case PENGUIN_SOLDIER:
        return Ov002_CountFittingSlotsOf(effect, 1 - effect->player) > 0;
    case ARCHFIEND_OF_GILFER:
        return Ov002_AiPickEquipTarget(effect, 1 - effect->player, -1, 0) >= 0;
    case D_D_WARRIOR_LADY: {
        if (BATTLE.player != BATTLE.other) {
            Ov002Slot *slots = DUEL.players[effect->player & 1].slots;

            if (effect->copy != COPY(slots[effect->slot].card)) {
                return 1;
            }
            if (effect->player == BATTLE.player) {
                Ov002Slot *targets = DUEL.players[BATTLE.other & 1].slots;

                if (targets[BATTLE.otherSlot].card.id) {
                    return 1;
                }
            }
        }
        return 0;
    }
    case 0x14ab:
        return DUEL.players[effect->player & 1].lifePoints >= 4500;
    case TREEBORN_FROG:
        if (!Ov002_IsSummonTypeAndAttributeAllowed(effect->player, effect->id)) {
            return 0;
        }
        if (Ov002_CountActiveCards(KING_TIGER_WANGHU)) {
            return 0;
        }
        /* Fall through. */
    case SINISTER_SERPENT:
        return Ov002_IsCardEffectNegated(effect) == 0;
    case MOBIUS_THE_FROST_MONARCH:
        return Ov002_CountFittingSlotsOf(effect, 1 - effect->player) > 0;
    case 0x18e0:
        return Ov002_CountSpellsAndTraps(1 - actingPlayer) > 0;
    case 0x1593:
        return SLOT(effect->player, FIELD_SLOT).card.id == 0;
    case GIANT_RAT:
    case UFO_TURTLE:
    case SHINING_ANGEL:
    case MOTHER_GRIZZLY:
    case FLYING_KAMAKIRI_1:
    case MYSTIC_TOMATO:
    case UFOROID:
    case 0x1939:
        if (Ov002_AiCountEnabledMonstersByTest(1 - actingPlayer, Ov002_AiIsMultipleAttackMonster)) {
            return 0;
        }
        return Ov002_CountListableCards(actingPlayer, effect->id,
                Ov002_GetCardListArgument(effect)) > 0;
    case BERFOMET:
    case 0x136a:
    case BIRDFACE:
    case PYRAMID_TURTLE:
    case 0x15b6:
    case APPRENTICE_MAGICIAN:
    case 0x17c5:
    case 0x17e5:
    case MASKED_DRAGON:
    case GREEN_GADGET:
    case RED_GADGET:
    case YELLOW_GADGET:
    case MOKEY_MOKEY_KING:
    case 0x1867:
    case T_A_D_P_O_L_E:
    case HYDROGEDDON:
    case 0x19c5:
    case MACRO_COSMOS:
        return Ov002_CountListableCards(actingPlayer, effect->id,
                Ov002_GetCardListArgument(effect)) > 0;
    case BLACK_LUSTER_SOLDIER_ENVOY_OF_THE_BEGINNING:
    case ELEMENT_DRAGON:
    case 0x1826:
    case 0x1861:
    case 0x19d3:
    case RUIN_QUEEN_OF_OBLIVION: {
        /* Yes if this monster beats one of the opponent's, or if there are none. */
        count = 0;
        attack = Ov002_GetSlotAttack(effect->player, effect->slot);
        opponent = 1 - actingPlayer;
        row = (char *)&DUEL.players[opponent & 1];
        slotEntry = (Ov002Slot *)(row + 0x30);
        for (i = 0; i <= LAST_MONSTER_SLOT; i++, slotEntry++, row += sizeof(Ov002Slot)) {
            if (slotEntry->card.id) {
                Ov002_AiGetMonsterStats(opponent, i, stats);
                /* row + 0x36 is the battle position of the slot. */
                if (attack > (*(u16 *)(row + 0x36) ? stats[AI_STAT_DEFENCE] :
                        stats[AI_STAT_ATTACK])) {
                    return 1;
                }
                count++;
            }
        }
        return count == 0;
    }
    case 0x1967: {
        u32 handIndex = 0;

        if (handIndex < *(u32 *)(gOv002_HandCounts + PLAYER_OFFSET(actingPlayer))) {
            do {
                if (Ov002_AiPrefersDiscard(DUEL.players[actingPlayer & 1].hand[handIndex].id, 0,
                        0)) {
                    return 1;
                }
                handIndex++;
            } while (handIndex < DUEL.players[actingPlayer & 1].handCount);
        }
        return 0;
    }
    case 0x14c4:
    case 0x1a97:
        if (Ov002_CountListableCards(actingPlayer, effect->id, Ov002_GetCardListArgument(effect))) {
            return Ov002_CountMonstersInHand(actingPlayer) < 2;
        }
        return 0;
    case MAGICAL_BLAST:
        if (*(u32 *)(gOv002_Duel_DeckCount + PLAYER_OFFSET(actingPlayer)) == 1) {
            return 1;
        }
        return Ov002_AiUsesMagicalBlast(effect, 0);
    case HEART_OF_THE_UNDERDOG:
        return *(u32 *)(gOv002_Duel_DeckCount + PLAYER_OFFSET(actingPlayer)) >= 5;
    case WEAPON_CHANGE:
        return Ov002_AiPickSlotByScore(effect->player, Ov002_GetFittingSlotsInCurrentMode(effect),
                Ov002_AiScoreDefenseMinusAttack) >= 0;
    case 0x1a6d:
    case ELEMENTAL_HERO_AQUA_NEOS:
    case 0x1a6f:
    case 0x1b4c:
    case 0x1b4d:
    case 0x1b4e:
        return 0;
    case DESTINY_HERO_DASHER:
        if (Ov002_CountInHandAtOrAboveLevel(effect->player, 5)) {
            return 1;
        }
        return Ov002_CountMonstersInHand(effect->player) >= 3;
    default:
        return 1;
    }
}
