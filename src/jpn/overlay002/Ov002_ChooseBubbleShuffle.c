#include "../game/ov002_duel.h"

struct Card {
    unsigned short id;
    unsigned short bit : 1;
    unsigned short rest : 15;
};
struct State { char pad[0x5b8]; int state; };
extern struct State data_ov002_022ce1a8;

extern void Ov002_ShowPrompt(int player, int text);
extern void Ov002_StartSlotSelection(int player, int selectionCard, int filter);
extern int Ov002_IsTargetPicked(void);
extern void Ov002_AddTarget(struct Card *effect, int player, int slot);
extern int Ov002_FitsSlotOwnFaceUpTargetByTypeOrId(struct Card *effect, int player, int slot);
extern int Ov002_FitsSlotTargetOpposingAttackMonster(struct Card *self, int player, int slot);

int Ov002_ChooseBubbleShuffle(struct Card *self) {
    switch (data_ov002_022ce1a8.state) {
    case 0:
        Ov002_ShowPrompt(self->bit, 0x7c);
        Ov002_StartSlotSelection(self->bit, self->id, (int)Ov002_FitsSlotOwnFaceUpTargetByTypeOrId);
        data_ov002_022ce1a8.state++;
        return 0;
    case 2:
        Ov002_ShowPrompt(self->bit, 0x64);
        Ov002_StartSlotSelection(self->bit, self->id, (int)Ov002_FitsSlotTargetOpposingAttackMonster);
        data_ov002_022ce1a8.state++;
        return 0;
    case 1:
    case 3:
        if (Ov002_IsTargetPicked()) {
            Ov002_AddTarget(self, data_ov002_022cf08c.selectedPlayer,
                data_ov002_022cf08c.selectedArea + data_ov002_022cf08c.selectedIndex);
            data_ov002_022ce1a8.state++;
            return 0;
        } else {
            data_ov002_022ce1a8.state--;
            return 0;
        }
    default:
        return 1;
    }
}
