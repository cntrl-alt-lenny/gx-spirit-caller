#include "../game/ov002_summon.h"
#include "../game/ov002_costs.h"
#include "../game/ov002_summon_materials.h"

enum { ASK_ONE = 10, DISCARD_REST = 15 };

/* After the tribute, discard one card per call, keeping the copy being summoned. */
int Ov002_PaySummonCostCard6476(void) {
    u32 phase = SUMMON.phase;
    switch (phase) {
    case 0:
        SUMMON.phase = ASK_ONE;
        /* fall through */
    default: {
        int result = Ov002_ChooseSummonTributes();
        if (result != 1) {
            return result;
        }
        SUMMON.phase = DISCARD_REST;
        return 0;
    }

    case DISCARD_REST: {
        u32 player = SUMMON.player;
        if (gOv002_Duel.players[player & 1].handCount <= 1) {
            break;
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
    }
    return 1;
}
