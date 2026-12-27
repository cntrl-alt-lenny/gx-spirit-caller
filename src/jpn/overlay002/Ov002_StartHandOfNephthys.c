#include "game/ov002_choice_ids.h"
#include "../game/ov002_duel.h"

struct Obj { u16 id; u16 side:1; u16 slot:5; u16 rest:10; };
struct State { char pad[0x5b4]; int step; };
extern struct State data_ov002_022ce1a8;

extern void Ov002_ShowPrompt(int player, int text);
extern int Ov002_TributeOwnSlots(int arg0, int arg1);
extern int Ov002_EffectFitsSlot(int effect, int player, int slot);
extern void Ov002_StartKind10SlotSelection(int player, int selectionCard, int filter);
extern int Ov002_IsTargetPicked(void);
int Ov002_StartHandOfNephthys(struct Obj *self) {
    switch (data_ov002_022ce1a8.step) {
    case 0:
        Ov002_ShowPrompt(self->side, MSG_CHOOSE_TRIBUTE);
        data_ov002_022ce1a8.step++;
        return 0;
    case 1:
        Ov002_StartKind10SlotSelection(self->side, 1, (int)Ov002_EffectFitsSlot);
        data_ov002_022ce1a8.step++;
        return 0;
    case 2:
        if (Ov002_IsTargetPicked()) {
            int player = data_ov002_022cf08c.selectedPlayer;
            int slot = data_ov002_022cf08c.selectedArea + data_ov002_022cf08c.selectedIndex;
            int target = slot + (player << 4);
            int source = self->slot + (self->side << 4);
            unsigned mask = 1u << target;
            mask |= 1u << source;
            Ov002_TributeOwnSlots(self->side, mask);
            data_ov002_022ce1a8.step++;
            return 0;
        }
        data_ov002_022ce1a8.step--;
        return 0;
    default: return 1;
    }
}
