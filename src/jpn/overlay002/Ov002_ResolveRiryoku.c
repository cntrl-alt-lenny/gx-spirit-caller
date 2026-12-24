#include "../game/ov002_duel.h"

struct node {
    u16 kind;
    u16 pad2;
    u16 a:2; u16 b:1; u16 c:13;
};

extern int Ov002_IsTargetStillThere(void *self, int flag, int *outPtr);
extern int Ov002_GetSlotAttack(int a, int b);
extern int func_ov002_021d5918(void *self, int a1, int a2, u16 a3, u16 a4, u16 a5);

int Ov002_ResolveRiryoku(struct node *self) {
    int tmp, v1, v0;
    int a, b, c, d, n, i;
    if (self->b) return 0;
    if (Ov002_IsTargetStillThere(self, 0, &v0) != 0) {
        if (Ov002_IsTargetStillThere(self, 1, &v1) != 0) {
            a = v0 & 0xff;
            b = ((u16)v0 >> 8) & 0xff;
            c = v1 & 0xff;
            d = ((u16)v1 >> 8) & 0xff;
            n = (Ov002_GetSlotAttack(a, b) + 1) >> 1;
            if (data_ov002_022cf08c.players[a & 1].slots[b].active == 0) return 0;
            if (data_ov002_022cf08c.players[c & 1].slots[d].active == 0) return 0;
            i = n / 10;
            i = i * 2;
            func_ov002_021d5918(self, a, b, self->kind, 2, (u16)i);
            func_ov002_021d5918(self, c, d, self->kind, 2, (u16)(i + 1));
        }
    }
    return 0;
}
