#include "../game/ov002_ai.h"
#include "../game/ov002_effect_steps.h"
#include "../game/ov002_turn.h"

extern int Ov002_AskYesNoAboutCard(int question, int copy);
extern int Ov002_CountFaceUpCardsOf(int player, int id);
extern void Ov002_QueueCardActivation(int player, int area, int copy);
extern int Ov002_FilterManticoreOfDarknessCost(int a, int b, int c);
extern void Ov002_AiPickTarget(int player, int policy, Ov002AiFilter filter);
extern void Ov002_StartKind7LocalSelection(Ov002AiFilter filter);
extern int Ov002_IsTargetPicked(void);
extern void Ov002_SendHandCardToGrave(int player, void *card, int flags);
extern int Ov002_SendSlotWithoutSourceId(Ov002Effect *effect, int player, int slot);

/* Offers the activation, then asks to send a chosen card from the hand or field to the grave.
 * Returns -1 if the player declines. The computer declines while one is already face up. */
int Ov002_StartManticoreOfDarkness(Ov002Effect *effect) {
    switch (EFFECTS.startState) {
    case 0:
        if (PLAYER_TYPE[effect->player] == COMPUTER_PLAYER) {
            if (Ov002_CountFaceUpCardsOf(effect->player, effect->id) != 0) {
                TURN.dialogResult = 0;
            } else {
                TURN.dialogResult = 1;
            }
        } else {
            Ov002_AskYesNoAboutCard(MSG_ACTIVATE, effect->copy);
        }
        EFFECTS.startState++;
        return 0;
    case 1:
        if (TURN.dialogResult == 0) {
            return -1;
        }
        Ov002_QueueCardActivation(effect->player, effect->slot, effect->copy);
        EFFECTS.startState++;
        return 0;
    case 2:
        Ov002_ShowPrompt(effect->player, MSG_SEND_TO_GRAVE);
        if (PLAYER_TYPE[effect->player] == COMPUTER_PLAYER) {
            Ov002_AiPickTarget(effect->player, effect->id, Ov002_FilterManticoreOfDarknessCost);
        } else {
            Ov002_StartKind7LocalSelection(Ov002_FilterManticoreOfDarknessCost);
        }
        EFFECTS.startState++;
        return 0;
    case 3:
        if (Ov002_IsTargetPicked() != 0) {
            if (TURN.selectedArea == HAND) {
                Ov002_SendHandCardToGrave(TURN.selectedPlayer,
                        &DUEL.players[TURN.selectedPlayer & 1].hand[TURN.selectedIndex], 0);
            } else {
                Ov002_SendSlotWithoutSourceId(effect, TURN.selectedPlayer,
                        TURN.selectedArea + TURN.selectedIndex);
            }
            return 1;
        }
        EFFECTS.startState--;
        return 0;
    default:
        return 1;
    }
}
