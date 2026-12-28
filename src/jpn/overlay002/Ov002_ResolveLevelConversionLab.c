#include "../game/ov002_effect_steps.h"

extern int Ov002_RunCanActivateTest(Ov002Effect *effect, Ov002Effect *context);
extern int Ov002_GetOwnListableHandAction(int a, int b, int c);
extern void Ov002_AiPickTarget(int player, int policy, Ov002AiFilter filter);
extern void Ov002_StartKind7LocalSelection(Ov002AiFilter filter);
extern int Ov002_IsTargetPicked(void);
extern void Ov002_QueueShowHandCard(int player, int copy);
extern void Ov002_RequestDieRoll(int player, int slot);
extern void Ov002_SendHandCardToGrave(int a, void *b, int c);
extern void Ov002_QueueRemoveSlotEffectForCopy(int copy, int effect, int all);
extern void Ov002_QueueAddSlotEffectForCopy(int copy, int effect, int kindAndParameter,
        unsigned short value);

/* On one, send the selected card to the Graveyard or remove it instead. Other rolls mark its copy. */
int Ov002_ResolveLevelConversionLab(Ov002Effect *effect, Ov002Effect *previous) {
    int handIndex, roll, copy;
    Ov002CardWord *card;
    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        if (Ov002_RunCanActivateTest(effect, previous) == 0) {
            return 0;
        }
        if (PLAYER_TYPE[effect->player] == COMPUTER_PLAYER) {
            Ov002_AiPickTarget(effect->player, effect->id, Ov002_GetOwnListableHandAction);
        } else {
            Ov002_ShowPrompt(effect->player, 0x49);
            Ov002_StartKind7LocalSelection(Ov002_GetOwnListableHandAction);
        }
        return 0x7f;
    case 0x7f:
        if (Ov002_IsTargetPicked() == 0) {
            return RESOLVE_BEGIN;
        }
        handIndex = DUEL.selectedIndex;
        EFFECTS.targetIndex = handIndex;
        card = &DUEL.players[effect->player & 1].hand[handIndex];
        Ov002_QueueShowHandCard(effect->player, COPY_AT(card));
        return 0x7e;
    case 0x7e:
        Ov002_RequestDieRoll(effect->player, effect->slot);
        return 0x7d;
    case 0x7d:
        roll = DUEL.replyValues[0];
        if (roll == 1) {
            Ov002_SendHandCardToGrave(effect->player,
                    &DUEL.players[effect->player & 1].hand[EFFECTS.targetIndex], 0);
        } else {
            card = &DUEL.players[effect->player & 1].hand[EFFECTS.targetIndex];
            copy = COPY_AT(card);
            Ov002_QueueRemoveSlotEffectForCopy(copy, effect->id, 1);
            Ov002_QueueAddSlotEffectForCopy(copy, effect->id, 1, (u16)roll);
        }
        return 0;
    }
    return 0;
}
