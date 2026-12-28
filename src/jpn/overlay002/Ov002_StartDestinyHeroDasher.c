#include "../game/ov002_chain.h"
#include "game/ov002_choice_ids.h"

extern int gOv002_PlayerTypes[];

extern int Ov002_CanActivateSummonFromHandList(Ov002Effect *effect, Ov002Effect *context);
extern int Ov002_AiAnswerEffectPrompt(Ov002Effect *effect);
extern int Ov002_AskYesNoAboutCard(int question, int copy);
extern void Ov002_QueueCardActivation(int player, int area, int copy);
extern int Ov002_CountListableCards(int player, int card, int filter);
extern void Ov002_ShowPrompt(int player, int text);
extern void Ov002_AiPickTarget(int player, int policy, Ov002AiFilter filter);
extern void Ov002_StartKind7LocalSelection(Ov002AiFilter filter);
extern int Ov002_IsTargetPicked(void);
extern void Ov002_QueueShowHandCard(int player, int copy);
extern void Ov002_AddPlayerEffect(int player, int effectKey, int kindAndParameter, int value);
extern int Ov002_GetOwnListableHandAction(int a, int b, int c);

int Ov002_StartDestinyHeroDasher(Ov002Effect *effect, Ov002Effect *previous) {
    unsigned int i;
    int handIndex, count;
    switch (EFFECTS.startState) {
    case 0:
        if (Ov002_CanActivateSummonFromHandList(effect, previous) == 0) {
            return -1;
        }
        if (gOv002_PlayerTypes[effect->player] == 1) {
            gOv002_Duel.dialogResult = Ov002_AiAnswerEffectPrompt(effect);
        } else {
            Ov002_AskYesNoAboutCard(MSG_ACTIVATE, effect->copy);
        }
        EFFECTS.startState++;
        return 0;
    case 1:
        if (gOv002_Duel.dialogResult == 0) {
            return -1;
        }
        Ov002_QueueCardActivation(effect->player, effect->slot, effect->copy);
        count = 0;
        i = 0;
        if (i < gOv002_Duel.players[effect->player & 1].handCount) {
            do {
                if (Ov002_CountListableCards(effect->player, effect->id, i) != 0) {
                    handIndex = i;
                    count++;
                }
                i++;
            } while (i < gOv002_Duel.players[effect->player & 1].handCount);
        }
        if (count == 0) {
            return -1;
        }
        if (count == 1) {
            effect->targets[0] = COPY(DUEL.players[effect->player & 1].hand[handIndex]);
            EFFECTS.startState = 4;
            return 0;
        }
        EFFECTS.startState++;
        return 0;
    case 2:
        Ov002_ShowPrompt(effect->player, MSG_SUMMON_FROM_HAND);
        if (gOv002_PlayerTypes[effect->player] == 1) {
            Ov002_AiPickTarget(effect->player, effect->id, Ov002_GetOwnListableHandAction);
        } else {
            Ov002_StartKind7LocalSelection(Ov002_GetOwnListableHandAction);
        }
        EFFECTS.startState++;
        return 0;
    case 3:
        if (Ov002_IsTargetPicked() != 0) {
            effect->targets[0] =
                    COPY(DUEL.players[DUEL.selectedPlayer & 1].hand[DUEL.selectedIndex]);
            EFFECTS.startState++;
            return 0;
        }
        EFFECTS.startState--;
        return 0;
    case 4:
        Ov002_QueueShowHandCard(effect->player, effect->targets[0]);
        Ov002_AddPlayerEffect(effect->player, effect->id, 5, effect->copy);
        return 1;
    }
    return 0;
}
