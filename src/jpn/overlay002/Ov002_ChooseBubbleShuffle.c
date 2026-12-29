#include "../game/ov002_chain_state.h"
#include "../game/ov002_duel.h"
#include "../game/ov002_prompt.h"
#include "../game/ov002_target_monster.h"
#include "../game/ov002_target_slot.h"

struct Card {
    unsigned short id;
    unsigned short bit : 1;
    unsigned short rest : 15;
};

int Ov002_ChooseBubbleShuffle(struct Card *self) {
    switch (gOv002_Chain.choiceState) {
    case 0:
        Ov002_ShowPrompt(self->bit, 0x7c);
        Ov002_StartSlotSelection(self->bit, self->id, (int)Ov002_FitsSlotOwnFaceUpTargetByTypeOrId);
        gOv002_Chain.choiceState++;
        return 0;
    case 2:
        Ov002_ShowPrompt(self->bit, 0x64);
        Ov002_StartSlotSelection(self->bit, self->id, (int)Ov002_FitsSlotTargetOpposingAttackMonster);
        gOv002_Chain.choiceState++;
        return 0;
    case 1:
    case 3:
        if (Ov002_IsTargetPicked()) {
            Ov002_AddTarget((Ov002Effect *)self, gOv002_Duel.selectedPlayer,
                gOv002_Duel.selectedArea + gOv002_Duel.selectedIndex);
            gOv002_Chain.choiceState++;
            return 0;
        } else {
            gOv002_Chain.choiceState--;
            return 0;
        }
    default:
        return 1;
    }
}
