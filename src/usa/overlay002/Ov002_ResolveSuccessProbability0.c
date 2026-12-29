#include "../game/ov002_chain_state.h"
#include "../game/ov002_duel.h"
#include "../game/ov002_events.h"
#include "../game/ov002_piles.h"

struct arg { unsigned short a; unsigned short b0 : 1; unsigned short b1 : 15; };

int Ov002_ResolveSuccessProbability0(struct arg *p) {
    unsigned r;
    switch (gOv002_Chain.resolveResult) {
    case 0x80:
        Ov002_BeginEventGroup();
        gOv002_Chain.resolveValue = 0;
        return 0x7f;
    case 0x7f:
        if (gOv002_Chain.resolveValue++ >= 2) return 0x7e;
        r = Ov002_Random(gOv002_Duel.players[(1 - p->b0) & 1].extraCount);
        {
            int i = 1 - p->b0;
            Ov002_SendDeckCardsToGraveOrRemoveById(i, gOv002_Duel.players[i & 1].extra[r].id, 0, 1);
        }
        return 0x7f;
    case 0x7e:
        Ov002_EndEventGroup();
        return 0;
    }
    return 0;
}
