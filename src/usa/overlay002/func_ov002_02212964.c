#include "../game/ov002_effect.h"
#include "../game/ov002_chain_state.h"
#include "game/ov002_choice_ids.h"
#include "../game/ov002_duel.h"
#include "../game/ov002_list_actions.h"
#include "../game/ov002_piles.h"
#include "../game/ov002_prompt.h"

s32 Ov002_ResolveExtraDeckChoiceToGraveOrRemove(Ov002Effect *arg)
{
    if (arg->effectNegated) {
        return 0;
    }
    switch (gOv002_Chain.resolveResult) {
    case 0x80:
        if (gOv002_Duel.players[arg->player & 1].extraCount == 0) {
            return 0;
        }
        Ov002_ShowPrompt(arg->player, 0x1b);
        return 0x7f;
    case 0x7f:
        Ov002_OpenCardList(arg->player, LIST_CHOOSE_ONE, arg->id, 0);
        return 0x7e;
    case 0x7e: {
        s32 lo = Ov002_GetChosenListCard()->id;
        s32 z = 0;
        Ov002_SendDeckCardsToGraveOrRemoveByName(arg->player, lo, z, z);
        return 0;
    }
    }
    return 0;
}
