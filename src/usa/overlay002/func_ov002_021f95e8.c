#include "../game/ov002_duel.h"

struct St { u16 f0; u16 bit:1; u16 rest:15; u16 f4[4]; u16 fc; };
struct State { char pad[0x5b4]; int step; };
extern struct State data_ov002_022ce1a8;

extern int data_ov002_022cd664[];

extern void func_ov002_021ae320(int a, int b);
extern void func_ov002_021d7b50(void *arg0, int arg1);
extern void func_ov002_02259204(int arg0);
extern int func_ov002_0225930c(void);
extern int func_0202b89c(u32 id);
extern int func_ov002_021f9534(u32 player, int kind, int idx);
extern void func_ov002_022903f0(int player, int kind, int (*callback)(u32,int,int));
int func_ov002_021f95e8(struct St *p) {
    switch (data_ov002_022ce1a8.step) {
    case 0:
        func_ov002_021ae320(p->bit, 0x3a);
        if (data_ov002_022cd664[p->bit] == 1)
            func_ov002_022903f0(p->bit, 2, func_ov002_021f9534);
        else
            func_ov002_02259204((int)func_ov002_021f9534);
        data_ov002_022ce1a8.step++;
        return 0;
    case 1:
        if (func_ov002_0225930c() != 0) {
            int player = data_ov002_022cf08c.selectedPlayer;
            int idx = data_ov002_022cf08c.selectedIndex;
            func_ov002_021d7b50((void *)player, idx);
            p->fc = func_0202b89c(data_ov002_022cf08c.players[(u32)player & 1].hand[idx].id);
            return 1;
        }
        data_ov002_022ce1a8.step--;
        return 0;
    }
    return 0;
}
