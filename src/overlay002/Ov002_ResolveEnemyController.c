#include "ov002_core.h"

struct Node {
    u16 f0;      /* +0x0 */
    u16 b0 : 1;  /* +0x2 */
    char _pad[8];
    u16 fc;      /* +0xc */
};

extern int Ov002_IsTargetStillThere(void *self, int idx, int out);
extern int Ov002_EffectStillFitsSlot(void *effect, int player, int slot);
extern int Ov002_TryChangePosition(struct Ov002Self *self, int player, int idx, int arg3, int arg4);
extern int func_ov002_021d5a08(struct Ov002Self *arg0, int arg1,
                               int arg2, u16 arg3, u16 arg4, u16 arg5);
extern int Ov002_IsUnaffectedBySpell(int a, int b, int c);
extern int Ov002_CanChangeControl(int self, int idx, u16 id);
extern void Ov002_RequestChangeControl(int player, int slot);

int Ov002_ResolveEnemyController(struct Node *self) {
    int v, bit, field;

    if (Ov002_IsTargetStillThere(self, 0, 0) == 0)
        goto end;

    v = Ov002_GetTargetSlot((struct node *)self, 0);
    bit = (u8)v;
    field = (u8)((u16)v >> 8);

    if (Ov002_EffectStillFitsSlot(self, bit, field) == 0)
        goto end;

    switch (self->fc) {
    case 1:
        Ov002_TryChangePosition((struct Ov002Self *)self, bit, field, 0, 1);
        return 0;
    case 2:
        func_ov002_021d5a08((struct Ov002Self *)self, bit, field, self->f0, 1, self->b0);
        if (bit == self->b0)
            goto case2_end;
        if (Ov002_IsUnaffectedBySpell(bit, field, bit != self->b0) == 0) {
            if (Ov002_CanChangeControl(bit, field, self->f0) != 0)
                Ov002_RequestChangeControl(bit, field);
        }
    case2_end:
        return 0;
    default:
        goto end;
    }
end:
    return 0;
}
