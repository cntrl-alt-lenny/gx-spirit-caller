#include "../game/ov002_duel.h"

struct Self { u16 f0; u16 side:1; };
struct State { char pad[0x5b8]; int state; };
struct Context { int side; char pad[0x18]; int slot; };
extern struct State data_ov002_022ce1a8;
extern struct Context gOv002_Battle;
extern int data_ov002_022cd664[];

extern void Ov002_AddTarget(struct Self *effect, int player, int slot);
extern void Ov002_ShowFieldTargetPrompt(struct Self *self, int arg1);
extern int Ov002_EffectFitsSlot(int effect, int player, int slot);
extern int Ov002_CountFittingSlots(void *effect);
extern void Ov002_StartSlotSelection(int player, int selectionCard, int filter);
extern int Ov002_IsTargetPicked(void);
extern int Ov002_AiChooseEffectTarget(struct Self *effect, int previous, int policy);
int Ov002_ChooseDarkSpiritOfTheSilent(struct Self *self, int arg1) {
    switch (data_ov002_022ce1a8.state) {
    case 0:
        Ov002_AddTarget(self, gOv002_Battle.side, gOv002_Battle.slot);
        if (data_ov002_022cd664[self->side] == 1) {
            return Ov002_AiChooseEffectTarget(self, arg1, self->f0);
        }
        data_ov002_022ce1a8.state++;
        return 0;
    case 1:
        if (Ov002_CountFittingSlots(self) == 0) return 1;
        Ov002_ShowFieldTargetPrompt(self, arg1);
        Ov002_StartSlotSelection(self->side, self->f0, (int)Ov002_EffectFitsSlot);
        data_ov002_022ce1a8.state++;
        return 0;
    case 2:
        if (Ov002_IsTargetPicked() != 0) {
            Ov002_AddTarget(self, data_ov002_022cf08c.selectedPlayer, data_ov002_022cf08c.selectedArea + data_ov002_022cf08c.selectedIndex);
            data_ov002_022ce1a8.state++;
            return 0;
        } else {
            data_ov002_022ce1a8.state--;
            return 0;
        }
    default: return 1;
    }
}
