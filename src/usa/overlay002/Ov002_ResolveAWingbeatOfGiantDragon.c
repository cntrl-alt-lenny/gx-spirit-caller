#include "../game/ov002_duel.h"

struct Self { unsigned short id; unsigned short bit : 1; unsigned short rest : 15; unsigned short pad[3]; unsigned short flag; };
struct State { char pad[0x5a8]; int state; };
extern struct State data_ov002_022ce1a8;

extern int Ov002_CountFittingSlots(void *effect);
extern void Ov002_ShowPrompt(int player, int text);
extern void Ov002_StartSlotSelection(int player, int selectionCard, int filter);
extern int Ov002_EffectStillFitsSlot(int effect, int player, int slot);
extern int Ov002_IsTargetPicked(void);
extern int Ov002_ReturnSlotToHand(int a, int b, int c);
extern int Ov002_ResolveDestroyFittingSlots(void *effect, int unused1);
int Ov002_ResolveAWingbeatOfGiantDragon(struct Self *self, int arg) {
    switch (data_ov002_022ce1a8.state) {
    case 0x80:
        if (!Ov002_CountFittingSlots(self)) return 0;
        Ov002_ShowPrompt(self->bit, 0x6e);
        Ov002_StartSlotSelection(self->bit, self->id, (int)Ov002_EffectStillFitsSlot);
        return 0x7f;
    case 0x7f:
        if (Ov002_IsTargetPicked()) {
            if (Ov002_ReturnSlotToHand((int)self, data_ov002_022cf08c.selectedPlayer, data_ov002_022cf08c.selectedArea + data_ov002_022cf08c.selectedIndex)) return 0x7e;
            return 0;
        }
        return 0x80;
    case 0x7e:
        self->flag = 1;
        Ov002_ResolveDestroyFittingSlots(self, arg);
        return 0;
    }
    return 0;
}
