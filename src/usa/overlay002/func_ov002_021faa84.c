#include "../game/ov002_duel.h"

typedef struct { unsigned short opcode; unsigned short side:1; unsigned short slot:5; unsigned short rest:10; } Command;
struct State { char pad[0x5b4]; int step; };
extern struct State data_ov002_022ce1a8;

extern void func_ov002_021ae320(int a, int b);
extern void Ov002_OpenCardList(int a, int b, int c, int d);
extern u32 *func_ov002_021aff6c(int id);
extern void Ov002_QueueRemoveFromPlayByGraveCopy(int arg0, void *arg1, int arg2);
extern void func_ov002_021e2a4c(void);
extern void func_ov002_021e2b6c(void);
int func_ov002_021faa84(Command *p, int unused1) {
    u32 i;
    int n = 2;
    int op = p->opcode;
    if (op == 0x18f8) {
        n = data_ov002_022cf08c.players[p->side & 1].slots[p->slot].counter;
    }
    switch (data_ov002_022ce1a8.step) {
    case 0:
        func_ov002_021ae320(p->side, 0x56);
        data_ov002_022ce1a8.step++;
        return 0;
    case 1:
        if (n >= 32) n = 32;
        Ov002_OpenCardList(p->side, n + 6, op, 0);
        data_ov002_022ce1a8.step++;
        return 0;
    case 2:
        func_ov002_021e2a4c();
        for (i = 0; i < data_ov002_022cf08c.dialogResult; i++) {
            u32 *entry = func_ov002_021aff6c(i + 1);
            Ov002_QueueRemoveFromPlayByGraveCopy(p->side, entry, 0);
        }
        func_ov002_021e2b6c();
        return 1;
    default:
        return 1;
    }
}
