#include "../game/ov002_chain_state.h"
#include "game/ov002_choice_ids.h"
#include "../game/ov002_duel.h"
#include "../game/ov002_list_actions.h"
#include "../game/ov002_piles.h"
#include "../game/ov002_prompt.h"

struct Hdr {
    u16 w0;
    u16 b0 : 1;
    u16 mid : 15;
    u16 p0 : 2;
    u16 b2 : 1;
    u16 rest : 13;
};

s32 Ov002_ResolveExtraDeckChoiceToGraveOrRemove(struct Hdr *arg)
{
    if (arg->b2) {
        return 0;
    }
    switch (gOv002_Chain.resolveResult) {
    case 0x80:
        if (gOv002_Duel.players[arg->b0 & 1].extraCount == 0) {
            return 0;
        }
        Ov002_ShowPrompt(arg->b0, 0x1b);
        return 0x7f;
    case 0x7f:
        Ov002_OpenCardList(arg->b0, LIST_CHOOSE_ONE, arg->w0, 0);
        return 0x7e;
    case 0x7e: {
        s32 lo = Ov002_GetChosenListCard()->id;
        s32 z = 0;
        Ov002_SendDeckCardsToGraveOrRemoveById(arg->b0, lo, z, z);
        return 0;
    }
    }
    return 0;
}
