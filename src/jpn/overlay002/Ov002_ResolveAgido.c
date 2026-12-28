#include "../game/ov002_effect_steps.h"

extern int Ov002_AskYesNo(int text);
extern int Ov002_CountFreeMonsterZones(int player);
extern int Ov002_CanSpecialSummon(int player);
extern void Ov002_RequestDieRoll(int player, int slot);
extern void Ov002_StartSpecialSummonAskPosition(int player, Ov002CardWord *card, int faceUp,
        int sourceAndFlags);

/* Use the die roll as the filter for both the initial check and the summon list. */
int Ov002_ResolveAgido(Ov002Effect *effect) {
    switch (EFFECTS.resolveResult) {
    case RESOLVE_BEGIN:
        if (Ov002_CanSpecialSummon(effect->player) == 0) {
            return 0;
        }
        if (Ov002_CountFreeMonsterZones(effect->player) == 0) {
            return 0;
        }
        Ov002_RequestDieRoll(effect->player, effect->slot);
        return 0x7f;
    case 0x7f:
        if (Ov002_ListCards(effect->player, effect->id, DUEL.replyValues[0]) == 0) {
            return 0;
        }
        if (PLAYER_TYPE[effect->player] == COMPUTER_PLAYER) {
            DUEL.dialogResult = 1;
        } else {
            Ov002_AskYesNo(MSG_ASK_SPECIAL_SUMMON);
        }
        return 0x7e;
    case 0x7e:
        if (DUEL.dialogResult == 0) {
            return 0;
        }
        Ov002_OpenCardList(effect->player, LIST_CHOOSE_ONE, effect->id,
                DUEL.replyValues[0]);
        return 0x7d;
    case 0x7d:
        Ov002_StartSpecialSummonAskPosition(effect->player, Ov002_GetChosenListCard(), 1, 0);
        return 0;
    }
    return 0;
}
