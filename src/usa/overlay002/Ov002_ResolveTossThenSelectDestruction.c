#include "game/ov002_choice_ids.h"
#include "../game/ov002_duel.h"

struct Entry { unsigned short id; unsigned short player:1; unsigned short index:5; unsigned short rest:10; };
struct State { char pad[0x5a8]; int state; int count; };
extern struct State data_ov002_022ce1a8;

extern void Ov002_ShowPrompt(int player, int text);
extern int Ov002_DestroySlot(int arg0, int arg1, int arg2);
extern void func_ov002_021e2a4c(void);
extern void func_ov002_021e2b6c(void);
extern int Ov002_CountSlotsWhere(void *effect, int (*test)());
extern int Ov002_FitsSlotDestroyAllMonsters(void *effect, int player, int slot);
extern void Ov002_StartSlotSelection(int player, int selectionCard, int filter);
extern int Ov002_IsTargetPicked(void);
extern void Ov002_RequestCoinToss(int player, int slot, int count, int prediction);
int Ov002_ResolveTossThenSelectDestruction(struct Entry *self) {
    switch(data_ov002_022ce1a8.state) {
    case 0x80:
        Ov002_RequestCoinToss(self->player, self->index, 3, 1);
        return 0x7f;
    case 0x7f:
        if (data_ov002_022cf08c.replyValues[1] == 0) return 0;
        if (Ov002_CountSlotsWhere(self, Ov002_FitsSlotDestroyAllMonsters) == 0) return 0;
        func_ov002_021e2a4c();
        data_ov002_022ce1a8.count = 0;
        return 0x7e;
    case 0x7e:
        if (Ov002_CountSlotsWhere(self, Ov002_FitsSlotDestroyAllMonsters) == 0) return 0x7c;
        if (data_ov002_022ce1a8.count == 0) Ov002_ShowPrompt(self->player, MSG_DESTROY_MONSTER);
        Ov002_StartSlotSelection(self->player, self->id, (int)Ov002_FitsSlotDestroyAllMonsters);
        return 0x7d;
    case 0x7d:
        if (Ov002_IsTargetPicked() != 0) {
            Ov002_DestroySlot((int)self, data_ov002_022cf08c.selectedPlayer, data_ov002_022cf08c.selectedArea + data_ov002_022cf08c.selectedIndex);
            data_ov002_022ce1a8.count++;
            if (data_ov002_022ce1a8.count < data_ov002_022cf08c.replyValues[1]) return 0x7e;
            else return 0x7c;
        }
        return 0x7e;
    case 0x7c:
        func_ov002_021e2b6c();
        return 0;
    }
    return 0;
}
