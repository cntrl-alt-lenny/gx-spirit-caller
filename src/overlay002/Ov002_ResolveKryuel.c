#include "game/ov002_duel.h"

struct node {
    u16 kind;
    u16 owner:1; u16 slot:5; u16 rest:10;
    u16 pad4;
    u16 count;
    u16 arr8[5];
    u16 f18;
};
struct Node;
struct State { char pad[0x5a8]; int state; };
extern struct State data_ov002_022ce288;
extern int data_ov002_022cd744[];

extern int Ov002_IsTargetStillThere(struct Node *self, int idx, int *out);
extern u16 Ov002_GetTargetSlot(struct node *arg0, int arg1);
extern int func_ov002_0225764c(int arg0, int arg1, int arg2);
extern unsigned int Ov002_Random(unsigned int x);
extern int func_ov002_021ae664(int x);
extern void func_ov002_0226b22c(int arg0, int arg1, int arg2, int arg3);
extern int func_ov002_0220e74c(void *x, int arg);
int Ov002_ResolveKryuel(struct node *self, int arg) {
    int pair;
    switch (data_ov002_022ce288.state) {
    case 0x80:
        if (Ov002_IsTargetStillThere((struct Node *)self, 0, 0)) {
            pair = Ov002_GetTargetSlot(self, 0);
            if (func_ov002_0225764c((int)self, (unsigned char)pair, (unsigned char)((u16)pair >> 8))) {
                if (data_ov002_022cd744[self->owner] == 1)
                    data_ov002_022cf16c.dialogResult = Ov002_Random(2);
                else
                    func_ov002_021ae664(0x38);
                return 0x7f;
            }
        }
        return 0;
    case 0x7f:
        func_ov002_0226b22c(self->owner, self->slot, 1, data_ov002_022cf16c.dialogResult);
        return 0x7e;
    case 0x7e:
        if (data_ov002_022cf16c.replyValues[1] == 0) return 0;
        return func_ov002_0220e74c(self, arg);
    }
    return 0;
}
