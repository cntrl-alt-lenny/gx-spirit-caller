#include "../game/ov002_summon.h"

extern char gOv002_HandCounts[];
enum { ASK_ONE = 10, DISCARD_REST = 15 };

extern int Ov002_ChooseSummonTributes(void);
extern void Ov002_DiscardHandCardAsCost(int player, int handIndex);

/* After the tribute, discard one card per call, keeping the copy being summoned. */
int Ov002_PaySummonCostCard6476(void) {
    u32 phase = SUMMON.phase;
    if (phase == 0) {
        goto startTribute;
    }
    if (phase != DISCARD_REST) {
        goto chooseTribute;
    }
    goto discardRest;

startTribute:
    SUMMON.phase = ASK_ONE;

chooseTribute: {
    int result = Ov002_ChooseSummonTributes();
    if (result != 1) {
        return result;
    }
    SUMMON.phase = DISCARD_REST;
    return 0;
}

discardRest: {
    u32 player = SUMMON.player;
    int playerOffset = (player & 1) * sizeof(Ov002Player);
    if (*(u32 *)(gOv002_HandCounts + playerOffset) <= 1) {
        goto done;
    }
    {
        u32 firstWord = *(u32 *)&DUEL.players[player & 1].hand[0];
        u32 copyIndex = (u32)(firstWord << 2) >> 24;
        u32 owner = (u32)(firstWord << 18) >> 31;
        u32 firstCopy = owner + (copyIndex << 1);
        Ov002_DiscardHandCardAsCost((int)player, (firstCopy == SUMMON.copy) ? 1 : 0);
    }
    return 0;
}
done:
    return 1;
}
