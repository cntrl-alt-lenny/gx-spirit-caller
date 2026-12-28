#include "../game/ov002_summon.h"

extern int Ov002_ChooseSummonTributes(void);
extern void Ov002_ShowPrompt(int player, int text);
extern int Ov002_IsTargetPicked(void);
extern void Ov002_DiscardHandCardAsCost(int player, int handIndex);
extern int Ov002_FilterTheTrickyDiscard(int player, int area, int handIndex);
extern void Ov002_AiPickTarget(int player, int policy, Ov002AiFilter filter);
extern void Ov002_StartKind7LocalSelection(Ov002AiFilter filter);

/* Keep the separate branches for the original order of the selection and retry paths. */
int Ov002_PayTheTrickyCost(void) {
    u32 special = SUMMON.specialSummon;
    if (special == 0) {
        goto normalSummon;
    }
    {
        u32 phase = SUMMON.phase;
        if (phase == 0) {
            goto chooseDiscard;
        }
        if (phase != 1) {
            goto done;
        }
        goto discard;
    }

chooseDiscard: {
    u32 player = SUMMON.player;
    int playerType = PLAYER_TYPE[player];
    if (playerType != COMPUTER_PLAYER) {
        goto askPlayer;
    }
    {
        Ov002_AiPickTarget((int)player, SUMMON.card, Ov002_FilterTheTrickyDiscard);
    }
    goto waitForChoice;
askPlayer:
    Ov002_ShowPrompt((int)player, 0xeb);
    Ov002_StartKind7LocalSelection(Ov002_FilterTheTrickyDiscard);
    /* fallthrough */
}
waitForChoice:
    gOv002_Summon_Phase.phase = gOv002_Summon_Phase.phase + 1;
    return 0;

discard:
    if (Ov002_IsTargetPicked() == 0) {
        goto retry;
    }
    Ov002_DiscardHandCardAsCost(DUEL.selectedPlayer, DUEL.selectedIndex);
    goto done;
retry:
    gOv002_Summon_Phase.phase = gOv002_Summon_Phase.phase - 1;
    return 0;

done:
    return 1;

normalSummon:
    return Ov002_ChooseSummonTributes();
}
