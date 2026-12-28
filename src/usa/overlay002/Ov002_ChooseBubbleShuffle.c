#include "../game/ov002_duel.h"
#include "../game/ov002_effect.h"

struct Card {
    unsigned short id;
    unsigned short bit : 1;
    unsigned short rest : 15;
};
struct State { char pad[0x5b8]; int state; };
extern struct State gOv002_Chain;

extern void Ov002_ShowPrompt(int player, int text);
extern void Ov002_StartSlotSelection(int player, int selectionCard, int filter);
extern int Ov002_IsTargetPicked(void);
extern int Ov002_FitsSlotOwnFaceUpTargetByTypeOrId(Ov002Effect *effect, int player, int slot);
extern int Ov002_FitsSlotTargetOpposingAttackMonster(Ov002Effect *effect, int player, int slot);

int Ov002_ChooseBubbleShuffle(struct Card *self) {
    switch (gOv002_Chain.state) {
    case 0:
        Ov002_ShowPrompt(self->bit, 0x7c);
        Ov002_StartSlotSelection(self->bit, self->id, (int)Ov002_FitsSlotOwnFaceUpTargetByTypeOrId);
        gOv002_Chain.state++;
        return 0;
    case 2:
        Ov002_ShowPrompt(self->bit, 0x64);
        Ov002_StartSlotSelection(self->bit, self->id, (int)Ov002_FitsSlotTargetOpposingAttackMonster);
        gOv002_Chain.state++;
        return 0;
    case 1:
    case 3:
        if (Ov002_IsTargetPicked()) {
            Ov002_AddTarget((Ov002Effect *)self, gOv002_Duel.selectedPlayer,
                gOv002_Duel.selectedArea + gOv002_Duel.selectedIndex);
            gOv002_Chain.state++;
            return 0;
        } else {
            gOv002_Chain.state--;
            return 0;
        }
    default:
        return 1;
    }
}
