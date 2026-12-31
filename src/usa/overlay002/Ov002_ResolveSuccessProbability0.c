#include "../game/ov002_effect.h"
#include "../game/ov002_chain_state.h"
#include "../game/ov002_duel.h"
#include "../game/ov002_events.h"
#include "../game/ov002_piles.h"

int Ov002_ResolveSuccessProbability0(Ov002Effect *p) {
    unsigned r;
    switch (gOv002_Chain.resolveResult) {
    case 0x80:
        Ov002_BeginEventGroup();
        gOv002_Chain.resolveValue = 0;
        return 0x7f;
    case 0x7f:
        if (gOv002_Chain.resolveValue++ >= 2) {
            return 0x7e;
        }
        r = Ov002_Random(gOv002_Duel.players[(1 - p->player) & 1].extraCount);
        {
            int i = 1 - p->player;
            Ov002_SendDeckCardsToGraveOrRemoveByName(i, gOv002_Duel.players[i & 1].extra[r].id, 0, 1);
        }
        return 0x7f;
    case 0x7e:
        Ov002_EndEventGroup();
        return 0;
    }
    return 0;
}
