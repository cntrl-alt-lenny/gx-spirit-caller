#include "../game/ov002_duel.h"

struct Arg {
    u16 f0;
    u16 player:1; u16 kind:5; u16 pad2:10;
    u16 a:1; u16 b:1; u16 c:1; u16 pad4:3; u16 key:9; u16 pad5:1;
    u16 f6; u16 f8;
};
struct State { char pad[0x5a8]; int state; };

extern struct State data_ov002_022ce1a8;

extern int data_ov002_022cd664[];
extern void func_ov002_021ae320(int a, int b);
extern int func_ov002_021de3c0(int arg0, int arg1, int arg2);
extern int func_ov002_02257564(int arg0, int arg1, int arg2);
extern int func_ov002_022576f4(void *self);
extern void func_ov002_02259274(int arg0, int arg1, int arg2);
extern int func_ov002_0225930c(void);
int func_ov002_022208c4(struct Arg *p) {
    int key;
    Ov002CardWord *row;
    if (p->c) return 0;
    key = p->key;
    row = &data_ov002_022cf08c.players[p->player & 1].slots[p->kind].card;
    if (key != row->index * 2 + row->player) return 0;
    if (p->f8 == 0) return 0;
    switch (data_ov002_022ce1a8.state) {
    case 0x80:
        if (func_ov002_022576f4(p) == 0) return 0;
        if (data_ov002_022cd664[p->player] == 1) {
            int j;
            int i;
            for (i=0; i<2; i++) {
                int player = p->player ^ (i == 0 ? 1 : 0);

                for (j=0; j<=4; j++) {
                    if (func_ov002_02257564((int)p,player,j)) {
                        func_ov002_021de3c0((int)p,player,j);
                        return 0;
                    }
                }
            }
            return 0;
        }
        func_ov002_021ae320(p->player,0x6d);
        func_ov002_02259274(p->player,p->f0,(int)func_ov002_02257564);
        return 0x7f;
    case 0x7f:
        if (func_ov002_0225930c() == 0) return 0x80;
        func_ov002_021de3c0((int)p,data_ov002_022cf08c.selectedPlayer,data_ov002_022cf08c.selectedArea + data_ov002_022cf08c.selectedIndex);
        return 0;
    default: return 0;
    }
}
