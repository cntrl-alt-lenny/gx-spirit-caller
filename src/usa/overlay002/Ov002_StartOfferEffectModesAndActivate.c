#include "../game/ov002_effect_steps.h"

/* Bits for Ov002_AskFromFourOptions. The third option is to do nothing, and always there. */
enum { OPTION_FIRST = 1, OPTION_SECOND = 2, OPTION_NONE = 4 };
enum { TEXT_NO_OPTION = 0x1ac };            /* what Ov002_GetEffectOptionMessage falls back to */

#define HAND_COUNT(p) (DUEL.players[(p) & 1].handCount)
#define DECK_COUNT(p) (DUEL.players[(p) & 1].deckCount)

extern int Ov002_IsTriggerEventMissing(Ov002Effect *effect);
extern int Ov002_CountFaceUpMonstersWhere(int player, int (*test)(int cardId));
extern int Card_IsElementalOrDestinyHero(int id);
extern int Ov002_CountMonsters(int player);
extern int Ov002_CountFittingSlotsOf(Ov002Effect *effect, int player);
extern int Ov002_GetEffectOptionMessage(int id, int index);
extern int Ov002_AskFromFourOptions(int text, int first, int second, int third, int fourth,
        u32 flags);
extern void Ov002_RequestShowSelection(int player, int effectId, int selection);
extern void Ov002_QueueCardActivation(int player, int area, int copy);
extern void Ov002_QueueLoseLifePointsAsCost(int player, int amount);

/* Offers the two effects of the card, as far as each is possible, and shows the other player what
 * was chosen. targets[2] keeps the option, counted from 1. The Winged Dragon of Ra also pays here:
 * 1000 life points for the first option; all but one for the second, which keeps the low 16 bits of
 * that amount in targets[0]. */
int Ov002_StartOfferEffectModesAndActivate(Ov002Effect *effect, Ov002Effect *unusedPrevious) {
    int options;
    int text;

    switch (EFFECTS.startState) {
    case 0:
        if (Ov002_IsTriggerEventMissing(effect)) {
            Ov002_ShowPrompt(effect->player, MSG_MISSED_TIMING);
            return -1;
        }
        options = OPTION_NONE;
        switch (effect->id) {
        case THE_WINGED_DRAGON_OF_RA:
            if (Ov002_CountFittingSlots(effect)) {
                if (DUEL.players[effect->player & 1].lifePoints > 1000) {
                    options |= OPTION_FIRST;
                }
            }
            if (DUEL.players[effect->player & 1].lifePoints > 1) {
                options |= OPTION_SECOND;
            }
            break;
        case DON_ZALOOG:
            if (HAND_COUNT(1 - effect->player)) {
                options |= OPTION_FIRST;
            }
            if (DECK_COUNT(1 - effect->player)) {
                options |= OPTION_SECOND;
            }
            break;
        case CLIFF_THE_TRAP_REMOVER:
            if (Ov002_CountFittingSlots(effect)) {
                options |= OPTION_FIRST;
            }
            if (DECK_COUNT(1 - effect->player)) {
                options |= OPTION_SECOND;
            }
            break;
        case DARK_SCORPION_CHICK_THE_YELLOW:
            if (Ov002_CountFittingSlots(effect)) {
                options |= OPTION_FIRST;
            }
            if (DECK_COUNT(1 - effect->player)) {
                options |= OPTION_SECOND;
            }
            break;
        case DARK_SCORPION_GORG_THE_STRONG:
            if (Ov002_CountFittingSlots(effect)) {
                options |= OPTION_FIRST;
            }
            if (DECK_COUNT(1 - effect->player)) {
                options |= OPTION_SECOND;
            }
            break;
        case DARK_SCORPION_MEANAE_THE_THORN:
            if (DECK_COUNT(effect->player)) {
                options |= OPTION_FIRST;
            }
            if (Ov002_CountListableCards(effect->player, effect->id, 0)) {
                options |= OPTION_SECOND;
            }
            break;
        case ELEMENTAL_HERO_AIRMAN:
            if (Ov002_CountFaceUpMonstersWhere(effect->player,
                    Card_IsElementalOrDestinyHero) > 1) {
                if (Ov002_CountFittingSlots(effect)) {
                    options |= OPTION_FIRST;
                }
            }
            if (DECK_COUNT(effect->player)) {
                options |= OPTION_SECOND;
            }
            break;
        }
        if (PLAYER_TYPE[effect->player] == COMPUTER_PLAYER) {
            TURN.dialogResult = 2;
            switch (effect->id) {
            case DARK_SCORPION_MEANAE_THE_THORN:
                if (Ov002_CountListableCards(effect->player, effect->id, 1)) {
                    TURN.dialogResult = 0;
                } else if (options & OPTION_SECOND) {
                    TURN.dialogResult = 1;
                }
                break;
            case DON_ZALOOG:
                if (options & OPTION_FIRST) {
                    TURN.dialogResult = 0;
                } else if (options & OPTION_SECOND) {
                    TURN.dialogResult = 1;
                }
                break;
            case THE_WINGED_DRAGON_OF_RA:
                if ((options & OPTION_SECOND) && TURN.turnPlayer == effect->player &&
                        (u32)TURN.phase <= BATTLE_PHASE &&
                        Ov002_CountMonsters(1 - effect->player) == 0) {
                    TURN.dialogResult = 1;
                } else if ((options & OPTION_FIRST) &&
                        Ov002_CountFittingSlotsOf(effect, 1 - effect->player)) {
                    TURN.dialogResult = 0;
                }
                break;
            case CLIFF_THE_TRAP_REMOVER:
            case DARK_SCORPION_GORG_THE_STRONG:
                if ((options & OPTION_FIRST) &&
                        Ov002_CountFittingSlotsOf(effect, 1 - effect->player)) {
                    TURN.dialogResult = 0;
                } else if (options & OPTION_SECOND) {
                    TURN.dialogResult = 1;
                }
                break;
            case DARK_SCORPION_CHICK_THE_YELLOW:
                if (Ov002_CountFittingSlotsOf(effect, 1 - effect->player)) {
                    TURN.dialogResult = 0;
                }
                break;
            case ELEMENTAL_HERO_AIRMAN:
                if ((options & OPTION_SECOND) &&
                        Ov002_CountListableCards(effect->player, effect->id, 0)) {
                    TURN.dialogResult = 1;
                }
                if ((options & OPTION_FIRST) &&
                        Ov002_CountFittingSlotsOf(effect, 1 - effect->player)) {
                    TURN.dialogResult = 0;
                }
                break;
            }
        } else {
            text = Ov002_GetEffectOptionMessage(effect->id, 0);
            Ov002_AskFromFourOptions(MSG_CHOOSE_EFFECT, text,
                    Ov002_GetEffectOptionMessage(effect->id, 1), TEXT_NO_OPTION, 0, options);
        }
        EFFECTS.startState++;
        return 0;
    case 1:
        effect->targets[2] = TURN.dialogResult + 1;
        Ov002_RequestShowSelection(1 - effect->player, effect->id, TURN.dialogResult);
        EFFECTS.startState++;
        return 0;
    case 2:
        if (effect->targets[2] == 3) {
            return -1;
        }
        Ov002_QueueCardActivation(effect->player, effect->slot, effect->copy);
        if (effect->id == THE_WINGED_DRAGON_OF_RA) {
            if (effect->targets[2] == 1) {
                Ov002_QueueLoseLifePointsAsCost(effect->player, 1000);
            }
            if (effect->targets[2] == 2) {
                effect->targets[0] = DUEL.players[effect->player & 1].lifePoints - 1;
                Ov002_QueueLoseLifePointsAsCost(effect->player,
                        DUEL.players[effect->player & 1].lifePoints - 1);
            }
        }
        return 1;
    }
    return 0;
}
