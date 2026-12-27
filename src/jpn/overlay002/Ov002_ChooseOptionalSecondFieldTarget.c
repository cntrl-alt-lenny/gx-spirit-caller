#include "../game/ov002_duel.h"

struct Self { u16 f0; u16 side:1; u16 rest:15; };
struct State { char pad[0x5b8]; int state; };
extern struct State data_ov002_022ce1a8;

extern int Ov002_CountFittingSlots(void *effect);
extern void Ov002_ShowPrompt(int player, int text);
extern void Ov002_StartSlotSelection(int player, int selectionCard, int filter);
extern int Ov002_IsTargetPicked(void);
extern void Ov002_AddTarget(struct Self *effect, int player, int slot);
extern int Ov002_CountFaceUpMonstersOfType(int player, int attr);
extern int Ov002_AskYesNo(int text);
extern int Ov002_FitsUnchosenSlot(void *arg0, int arg1, int arg2);
int Ov002_ChooseOptionalSecondFieldTarget(struct Self *self) {
    switch (data_ov002_022ce1a8.state) {
    case 0:
        if (Ov002_CountFittingSlots(self) == 0) return 1;
        Ov002_ShowPrompt(self->side, 0x6f);
        Ov002_StartSlotSelection(self->side, self->f0, (int)Ov002_FitsUnchosenSlot);
        data_ov002_022ce1a8.state++;
        return 0;
    case 1:
        if (Ov002_IsTargetPicked() != 0) {
            Ov002_AddTarget(self, data_ov002_022cf08c.selectedPlayer, data_ov002_022cf08c.selectedArea + data_ov002_022cf08c.selectedIndex);
            data_ov002_022ce1a8.state++;
            return 0;
        } else {
            data_ov002_022ce1a8.state--;
            return 0;
        }
    case 2:
        if (Ov002_CountFittingSlots(self) <= 1) return 1;
        if (Ov002_CountFaceUpMonstersOfType(self->side, 0xf) == 0) return 1;
        Ov002_AskYesNo(0x75);
        data_ov002_022ce1a8.state++;
        return 0;
    case 3:
        if (data_ov002_022cf08c.dialogResult == 0) return 1;
        Ov002_StartSlotSelection(self->side, self->f0, (int)Ov002_FitsUnchosenSlot);
        data_ov002_022ce1a8.state++;
        return 0;
    case 4:
        if (Ov002_IsTargetPicked() != 0) {
            Ov002_AddTarget(self, data_ov002_022cf08c.selectedPlayer, data_ov002_022cf08c.selectedArea + data_ov002_022cf08c.selectedIndex);
            return 1;
        } else {
            data_ov002_022ce1a8.state -= 2;
            return 0;
        }
    }
    return 0;
}
