#include "../game/ov002_card_word.h"
#include "../game/ov002_effect.h"
#include "../game/ov002_chain_state.h"
#include "../game/ov002_duel.h"
#include "../game/ov002_selection.h"
#include "../game/ov002_ai_targets.h"
#include "../game/ov002_battle.h"
#include "../game/ov002_field_selection.h"
#include "../game/ov002_prompt.h"
#include "../game/ov002_queue.h"
#include "../game/ov002_request.h"
#include "../game/ov002_summon.h"
#include "../game/ov002_summon_rules.h"

int Ov002_ResolveMausoleumOfTheEmperor(Ov002Effect *p) {

    int offset;
    int side = p->player ^ p->swapPlayer;
    switch (gOv002_Chain.resolveResult) {
    case 0x80: {
        u32 i;

        if (p->targets[0] == 0) {
            return 0;
        }
        offset = side & 1;
        i = 0;
        if (i < gOv002_Duel.players[offset].handCount) {

            do {
                if (Ov002_GetNormalSummonOrSetMaskByMode(
                            side,
                            gOv002_Duel.players[side & 1].hand[i].player +
                                    (gOv002_Duel.players[side & 1].hand[i].index << 1),
                            1, p->targets[0])) {
                    Ov002_ShowPrompt(side, 0x27);
                    return 0x7f;
                }
                i++;

            } while (i < gOv002_Duel.players[side & 1].handCount);
        }
        Ov002_QueueSetHandOpen(side, 1);
        return 0x78;
    }
    case 0x7f:
        gOv002_Selection.option = p->targets[0];
        if (gOv002_PlayerTypes[side] == 1) {
            Ov002_AiChooseHandSummonOrSet(side);
        } else {
            Ov002_StartLocalSelection(6);
        }
        return 0x7e;
    case 0x7e:
        if (gOv002_Duel.selectionDone == 0) {
            return 0x80;
        }
        if (gOv002_Duel.selectedAction != 4 && gOv002_Duel.selectedAction != 6) {
            return 0x7f;
        }
        Ov002_StartSelectedSummon(gOv002_Duel.selectedAction == 4 ? 1 : 0, 0, p->targets[0] + 1);
        return 0x7d;
    case 0x7d:
        return gOv002_Selection.flag3 ? 0x7f : 0;
    case 0x78:
        Ov002_RequestCardPrompt(1 - side, p->id);
        return 0x77;
    case 0x77:
        Ov002_QueueSetHandOpen(side, 0);
        return 0;
    }
    return 0;
}
