#include "../game/ov002_duel.h"

struct Entry { unsigned short id; unsigned short player:1; unsigned short index:5; unsigned short rest:10; };
struct State { char pad[0x5a8]; int state; int count; };
extern struct State data_ov002_022ce1a8;

extern void func_ov002_021ae320(int a, int b);
extern int func_ov002_021de3c0(int arg0, int arg1, int arg2);
/* Original calls supply fewer arguments than the definitions' unused slots. */
extern void func_ov002_021e2a4c();
extern void func_ov002_021e2b6c();
extern int func_ov002_02257790(void *self, int (*fn)());
extern int func_ov002_021e952c(void *self, int player, int idx);
extern void func_ov002_02259274(int arg0, int arg1, int arg2);
extern int func_ov002_0225930c(void);
extern void func_ov002_0226b13c(int arg0, int arg1, int arg2, int arg3);
int func_ov002_022312d4(struct Entry *self) {
    switch(data_ov002_022ce1a8.state) {
    case 0x80:
        func_ov002_0226b13c(self->player, self->index, 3, 1);
        return 0x7f;
    case 0x7f:
        if (data_ov002_022cf08c.replyValues[1] == 0) return 0;
        if (func_ov002_02257790(self, func_ov002_021e952c) == 0) return 0;
        func_ov002_021e2a4c();
        data_ov002_022ce1a8.count = 0;
        return 0x7e;
    case 0x7e:
        if (func_ov002_02257790(self, func_ov002_021e952c) == 0) return 0x7c;
        if (data_ov002_022ce1a8.count == 0) func_ov002_021ae320(self->player, 0x6d);
        func_ov002_02259274(self->player, self->id, (int)func_ov002_021e952c);
        return 0x7d;
    case 0x7d:
        if (func_ov002_0225930c() != 0) {
            func_ov002_021de3c0((int)self, data_ov002_022cf08c.selectedPlayer, data_ov002_022cf08c.selectedArea + data_ov002_022cf08c.selectedIndex);
            data_ov002_022ce1a8.count++;
            if (data_ov002_022ce1a8.count < data_ov002_022cf08c.replyValues[1]) return 0x7e;
            else return 0x7c;
        }
        return 0x7e;
    case 0x7c:
        func_ov002_021e2b6c(self);
        return 0;
    }
    return 0;
}
