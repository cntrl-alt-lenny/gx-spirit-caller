#include "game/ov002_duel.h"

struct Self { u16 id; u16 player:1; u16 :15; u16 pad[2]; u16 masks[2]; u16 value; };
struct node;
struct Node;
struct State { char pad[0x5a8]; int step; int count; };
extern struct State data_ov002_022ce288;

extern int data_ov002_022cd744[];
extern int Ov002_IsTargetStillThere(struct Node *self, int idx, int *out);
extern u16 Ov002_GetTargetSlot(struct node *arg0, int arg1);
extern int Ov002_EffectStillFitsSlot(int effect, int player, int slot);
extern int Ov002_GetSlotLevel(int player, int slot);
extern int Ov002_CountSlotsWhere(void *effect, int (*test)());
extern int Ov002_EffectFitsUnmarkedSlot(void *effect, int player, int slot);
extern void Ov002_ShowPrompt(int player, int text);
extern int Ov002_AskYesNo(int text);
extern void Ov002_StartSlotSelection(int player, int selectionCard, int filter);
extern int Ov002_IsTargetPicked(void);
extern void func_ov002_021d873c(int player, int area);
extern int Ov002_ReturnSlotsToHand(int a, int b);
int Ov002_ResolveTailSwipe(struct Self *self) {
    switch (data_ov002_022ce288.step) {
    case 0x80: {
        unsigned int result;
        unsigned short half;
        int a, b;
        if (Ov002_IsTargetStillThere((struct Node *)self, 0, 0) != 0) {
            result = Ov002_GetTargetSlot((struct node *)self, 0);
            a = result & 0xff;
            half = (unsigned short)result;
            b = (half >> 8) & 0xff;
            if (Ov002_EffectStillFitsSlot((int)self, a, b) != 0) {
                self->masks[1] = 0;
                self->masks[0] = 0;
                self->value = Ov002_GetSlotLevel(a, b);
                data_ov002_022ce288.count = 0;
                return 0x7f;
            }
        }
        return 0;
    }
    case 0x7f:
        if (Ov002_CountSlotsWhere(self, Ov002_EffectFitsUnmarkedSlot) == 0) return 0x7c;
        if (data_ov002_022ce288.count == 0) {
            Ov002_ShowPrompt(self->player, 0x61);
            data_ov002_022cf16c.dialogResult = 1;
        } else {
            if (data_ov002_022cd744[self->player] == 1) data_ov002_022cf16c.dialogResult = 1;
            else Ov002_AskYesNo(0x75);
        }
        return 0x7e;
    case 0x7e:
        if (data_ov002_022cf16c.dialogResult == 0) return 0x7c;
        Ov002_StartSlotSelection(self->player, self->id, (int)Ov002_EffectFitsUnmarkedSlot);
        return 0x7d;
    case 0x7d:
        if (Ov002_IsTargetPicked() != 0) {
            int side = data_ov002_022cf16c.selectedPlayer;
            int index = data_ov002_022cf16c.selectedArea + data_ov002_022cf16c.selectedIndex;
            self->masks[side] |= 1 << index;
            func_ov002_021d873c(side, index);
            data_ov002_022ce288.count++;
            return data_ov002_022ce288.count < 2 ? 0x7f : 0x7c;
        }
        return 0x7f;
    case 0x7c:
        Ov002_ReturnSlotsToHand((int)self, self->masks[0] | (self->masks[1] << 16));
        return 0;
    }
    return 0;
}
