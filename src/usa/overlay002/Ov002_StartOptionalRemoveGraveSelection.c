#include "../game/ov002_turn_view.h"
#include "../game/ov002_chain_state.h"
#include "game/ov002_choice_ids.h"
#include "../game/ov002_events.h"
#include "../game/ov002_list_actions.h"
#include "../game/ov002_prompt.h"
#include "../game/ov002_queue_moves.h"
#include "../game/ov002_start_effect.h"

typedef unsigned int u32;
typedef unsigned short u16;
struct Ov002CardWord;
int Ov002_StartOptionalRemoveGraveSelection(Ov002Effect *self, Ov002Effect *arg) {
    u32 i;
    int result, value;
    switch (gOv002_Chain.startState) {
    case 0: case 1: case 2:
        result = Ov002_StartOptionalActivation(self, arg);
        if (result != 1) {
            return result;
        }
        gOv002_Chain.startState = 5;
        return 0;
    case 5:
        Ov002_ShowPrompt(self->player, MSG_REMOVE_FROM_GRAVE);
        gOv002_Chain.startState++;
        return 0;
    case 6:
        value = Ov002_CountFittingSlots(self);
        Ov002_OpenCardList(self->player, ((value < 5 ? value : 5) < 0x20 ? (value < 5 ? value : 5) :
                0x20) + LIST_ADJUSTED_BASE, self->id, 0);
        gOv002_Chain.startState++;
        return 0;
    case 7:
        Ov002_BeginEventGroup();
        for (i = 0; i < data_ov002_022d008c.dialogResult; i++) {
            Ov002_QueueRemoveFromPlayByGraveCopy(self->player, Ov002_GetListCardByOrder(i + 1), 0);
        }
        Ov002_EndEventGroup();
        self->removal.removedCount = data_ov002_022d008c.dialogResult;
        return 1;
    default: return 1;
    }
}

