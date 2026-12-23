#include "../game/ov002_duel.h"

typedef struct {
    u16 a;
    u16 b : 1;
    u16 c : 5;
    u16 pad : 10;
} Obj;

typedef struct {
    char pad[0x5a8];
    int state;
} State;

extern State data_ov002_022ce1a8;
extern int data_ov002_022cd664[];

extern int func_ov002_021afff0(int a);
extern int func_ov002_021ae584(int a);
extern int func_ov002_021df728(Obj *o, int b, int c);
extern void func_ov002_0226b13c(int a, int b, int c, int d);

int func_ov002_02230e20(Obj *o)
{
    switch (data_ov002_022ce1a8.state) {
    case 0x80:
        if (data_ov002_022cd664[o->b] == 1) {
            data_ov002_022cf08c.dialogResult = func_ov002_021afff0(2);
        } else {
            func_ov002_021ae584(0x38);
        }
        return 0x7f;
    case 0x7f:
        func_ov002_0226b13c(o->b, o->c, 1, data_ov002_022cf08c.dialogResult);
        return 0x7e;
    case 0x7e:
        if (data_ov002_022cf08c.replyValues[1] != 0) {
            func_ov002_021df728(o, 1 - o->b, 0x3e8);
        } else {
            func_ov002_021df728(o, o->b, 0x3e8);
        }
        return 0;
    }
    return 0;
}
