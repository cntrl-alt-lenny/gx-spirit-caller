#include "../game/ov002_duel.h"

struct Entry { unsigned short id; unsigned short player:1; unsigned short index:5; unsigned short rest:10; };
struct State { char pad[0x5a8]; int state; int count; };
extern struct State data_ov002_022ce1a8;

extern void func_ov002_021ae320(int a, int b);
extern int Ov002_DestroySlot(int arg0, int arg1, int arg2);
extern void func_ov002_021e2a4c(void);
extern void func_ov002_021e2b6c(void);
extern int Ov002_CountSlotsWhere(void *self, int (*fn)());
extern int func_ov002_021e952c(void *self, int player, int idx);
extern void Ov002_StartSlotSelection(int arg0, int arg1, int arg2);
extern int Ov002_IsTargetPicked(void);
extern void func_ov002_0226b13c(int arg0, int arg1, int arg2, int arg3);
int func_ov002_022312d4(struct Entry *self) {
    switch(data_ov002_022ce1a8.state) {
    case 0x80:
        func_ov002_0226b13c(self->player, self->index, 3, 1);
        return 0x7f;
    case 0x7f:
        if (data_ov002_022cf08c.replyValues[1] == 0) return 0;
        if (Ov002_CountSlotsWhere(self, func_ov002_021e952c) == 0) return 0;
        func_ov002_021e2a4c();
        data_ov002_022ce1a8.count = 0;
        return 0x7e;
    case 0x7e:
        if (Ov002_CountSlotsWhere(self, func_ov002_021e952c) == 0) return 0x7c;
        if (data_ov002_022ce1a8.count == 0) func_ov002_021ae320(self->player, 0x6d);
        Ov002_StartSlotSelection(self->player, self->id, (int)func_ov002_021e952c);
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
