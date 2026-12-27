#include "../game/ov002_duel.h"

struct Self {
    unsigned short id;
    unsigned short bit : 1;
    unsigned short rest : 15;
};
struct State { char pad[0x5b8]; int state; };
extern struct State data_ov002_022ce1a8;

extern void Ov002_ShowPrompt(int player, int text);
extern void Ov002_AddTarget(struct Self *effect, int player, int slot);
extern int Ov002_FitsUnchosenSlot(void *arg0, int arg1, int arg2);
extern int Ov002_EffectFitsSlot(int effect, int player, int slot);
extern void Ov002_StartSlotSelection(int player, int selectionCard, int filter);
extern int Ov002_IsTargetPicked(void);

int Ov002_ChooseDDTrapHole(struct Self *self) {
    int side, slot;
    switch (data_ov002_022ce1a8.state) {
    case 0:
        for (side = 0; side < 2; side++) {
            for (slot = 0; slot <= 4; slot++) {
                if (Ov002_EffectFitsSlot((int)self, side, slot)) {
                    Ov002_AddTarget(self, side, slot);
                    data_ov002_022ce1a8.state++;
                    return 0;
                }
            }
        }
        return 1;
    case 1:
        Ov002_ShowPrompt(self->bit, 0x7b);
        data_ov002_022ce1a8.state++;
        return 0;
    case 2:
        Ov002_StartSlotSelection(self->bit, self->id, (int)Ov002_FitsUnchosenSlot);
        data_ov002_022ce1a8.state++;
        return 0;
    case 3:
        if (Ov002_IsTargetPicked()) {
            Ov002_AddTarget(self, data_ov002_022cf08c.selectedPlayer,
                data_ov002_022cf08c.selectedArea + data_ov002_022cf08c.selectedIndex);
            return 1;
        }
        data_ov002_022ce1a8.state -= 2;
        return 0;
    default:
        return 1;
    }
}
