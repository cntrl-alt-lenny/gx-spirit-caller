#include "../game/ov002_chain_state.h"
#include "../game/ov002_turn.h"
#include "../game/ov002_card_search.h"
#include "../game/ov002_prompt.h"
#include "../game/ov002_queue.h"
#include "../game/ov002_slot_effects.h"

int Ov002_ChooseLinkedCopyFromEffect(Ov002Effect *self) {
    int idx;
    switch (gOv002_Chain.choiceState) {
    case 0:
        idx = Ov002_GetSlotEffectValue(self->player, PLAYER_EFFECTS, 0x1415);
        if (idx >= 0) {
            Ov002_FindCard(idx);
            Ov002_AppendEffectChoice(self, (unsigned short)idx);
            Ov002_QueueRemoveSlotEffect(self->player, PLAYER_EFFECTS, self->id, 0);
        } else {
            return -1;
        }
        if (gOv002_PlayerTypes[self->player] == 1) {
            TURN.dialogResult = 1;
        } else {
            Ov002_AskYesNoAboutCard(0x35, idx);
        }
        gOv002_Chain.choiceState++;
        return 0;
    case 1:
        if (TURN.dialogResult != 0) {
            return 1;
        }
        return -1;
    default:
        return 1;
    }
}
