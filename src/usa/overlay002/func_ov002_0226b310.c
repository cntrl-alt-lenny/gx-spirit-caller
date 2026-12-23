#include "../game/ov002_duel.h"

extern int data_ov002_022cd664[];
extern int func_ov002_0226b1c8(int player, int kind, int slot);
extern int func_ov002_021ae690(int x);
extern void func_ov002_021d7880(void *arg0, int arg1, int arg2);
extern void func_ov002_021d78e0(void *arg0, int arg1);
extern void func_ov002_021d792c(void *arg0, int arg1);
extern void func_ov002_021d7b2c(void *a, void *b, void *c);
extern void func_ov002_021d7b50(void *arg0, int arg1);
extern void func_ov002_021e2a4c(int unused0);
extern void func_ov002_021e2b6c(int unused0);
extern void func_ov002_0225923c(int arg0);
extern int func_ov002_0225930c(void);
extern void func_ov002_022903f0(void *side, int kind, int (*callback)(int,int,int));
extern int func_ov002_0229acd0(int a, int b, int c, int d);
int func_ov002_0226b310(void *side, int count, int flags) {
    int f16;
    u32 i;
    int found = 0;
    i = 0;
    int f1 = flags & 1;
    int f2 = flags & 2;
    int f8 = flags & 8;
    f16 = flags & 16;
    int f32 = flags & 32;
    int f128 = flags & 128;
    if (i < data_ov002_022cf08c.players[(u32)side & 1].handCount) {
        do {
            if (func_ov002_0226b1c8((int)side, 11, i)) { found = 1; break; }
            i++;
        } while (i < data_ov002_022cf08c.players[(u32)side & 1].handCount);
    }
    switch (data_ov002_022cf08c.requestState) {
    case 0:
        if (!found) return 1;
        func_ov002_021e2a4c(data_ov002_022cf08c.requestState);
        data_ov002_022cf08c.replyValues[1] = count;
        data_ov002_022cf08c.requestState++;
    case 1:
        if (data_ov002_022cd664[(int)side] == 0) {
            if (f32) func_ov002_021ae690(0x3d);
            else if (f8) func_ov002_021ae690(0x14);
            else if (f1) func_ov002_021ae690(0x29);
            else func_ov002_021ae690(0xeb);
        }
        data_ov002_022cf08c.requestState++;
        return 0;
    case 2:
        if (!data_ov002_022cf08c.replyValues[1] || !found) {
            func_ov002_021e2b6c(data_ov002_022cf08c.replyValues[1]);
            return 1;
        }
        if (data_ov002_022cd664[(int)side] == 1) {
            func_ov002_022903f0(side, (!f16 && !f128) + 2, func_ov002_0226b1c8);
        } else {
            u32 index = data_ov002_022cf08c.players[(u32)side & 1].handCount - 1;
            if (index >= data_ov002_022cf08c.selectedIndex - 1) index = data_ov002_022cf08c.selectedIndex - 1;
            func_ov002_0229acd0(7, (int)side, 11, index);
            func_ov002_0225923c((int)func_ov002_0226b1c8);
        }
        data_ov002_022cf08c.requestState++;
        return 0;
    case 3:
        if (func_ov002_0225930c()) {
            data_ov002_022cf08c.replyValues[2] = data_ov002_022cf08c.selectedIndex;
            data_ov002_022cf08c.requestState++;
            return 0;
        }
        data_ov002_022cf08c.requestState -= 2;
        return 0;
    case 4:
        if (f32) {
            int selected = data_ov002_022cf08c.replyValues[2];
            if (f16) func_ov002_021d7b50(side, selected);
            else func_ov002_021d7b2c(side, &data_ov002_022cf08c.players[(u32)side & 1].hand[selected], (void *)(f2 != 0));
        } else {
            int selected = data_ov002_022cf08c.replyValues[2];
            if (f128) func_ov002_021d78e0(side, selected);
            else if (f16) func_ov002_021d792c(side, selected);
            else func_ov002_021d7880(side, selected, f2);
        }
        data_ov002_022cf08c.replyValues[1]--;
        data_ov002_022cf08c.requestState -= 2;
        return 0;
    }
    return 0;
}
