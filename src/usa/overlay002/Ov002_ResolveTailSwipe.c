#include "../game/ov002_duel.h"

struct Self { u16 id; u16 player:1; u16 :15; u16 pad[2]; u16 masks[2]; u16 value; };
struct node;
struct Node;
struct State { char pad[0x5a8]; int step; int count; };
extern struct State data_ov002_022ce1a8;

extern int data_ov002_022cd664[];
extern int Ov002_IsTargetStillThere(struct Node *self, int idx, int *out);
extern u16 Ov002_GetTargetSlot(struct node *arg0, int arg1);
extern int func_ov002_02257564(int arg0, int arg1, int arg2);
extern int Ov002_GetSlotLevel(int player, int slot);
extern int Ov002_CountSlotsWhere(void *self, int (*fn)());
extern int func_ov002_021e7494(void *arg0, int arg1, int arg2);
extern void func_ov002_021ae320(int a, int b);
extern int Ov002_AskYesNo(int x);
extern void Ov002_StartSlotSelection(int arg0, int arg1, int arg2);
extern int Ov002_IsTargetPicked(void);
extern void func_ov002_021d864c(int arg0, int arg1);
extern int Ov002_ReturnSlotsToHand(int a, int b);
int Ov002_ResolveTailSwipe(struct Self *self) {
    switch (data_ov002_022ce1a8.step) {
    case 0x80: {
        unsigned int result;
        unsigned short half;
        int a, b;
        if (Ov002_IsTargetStillThere((struct Node *)self, 0, 0) != 0) {
            result = Ov002_GetTargetSlot((struct node *)self, 0);
            a = result & 0xff;
            half = (unsigned short)result;
            b = (half >> 8) & 0xff;
            if (func_ov002_02257564((int)self, a, b) != 0) {
                self->masks[1] = 0;
                self->masks[0] = 0;
                self->value = Ov002_GetSlotLevel(a, b);
                data_ov002_022ce1a8.count = 0;
                return 0x7f;
            }
        }
        return 0;
    }
    case 0x7f:
        if (Ov002_CountSlotsWhere(self, func_ov002_021e7494) == 0) return 0x7c;
        if (data_ov002_022ce1a8.count == 0) {
            func_ov002_021ae320(self->player, 0x61);
            data_ov002_022cf08c.dialogResult = 1;
        } else {
            if (data_ov002_022cd664[self->player] == 1) data_ov002_022cf08c.dialogResult = 1;
            else Ov002_AskYesNo(0x75);
        }
        return 0x7e;
    case 0x7e:
        if (data_ov002_022cf08c.dialogResult == 0) return 0x7c;
        Ov002_StartSlotSelection(self->player, self->id, (int)func_ov002_021e7494);
        return 0x7d;
    case 0x7d:
        if (Ov002_IsTargetPicked() != 0) {
            int side = data_ov002_022cf08c.selectedPlayer;
            int index = data_ov002_022cf08c.selectedArea + data_ov002_022cf08c.selectedIndex;
            self->masks[side] |= 1 << index;
            func_ov002_021d864c(side, index);
            data_ov002_022ce1a8.count++;
            return data_ov002_022ce1a8.count < 2 ? 0x7f : 0x7c;
        }
        return 0x7f;
    case 0x7c:
        Ov002_ReturnSlotsToHand((int)self, self->masks[0] | (self->masks[1] << 16));
        return 0;
    }
    return 0;
}
