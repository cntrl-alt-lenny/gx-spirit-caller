#include "ov002_core.h"

typedef unsigned short u16;
typedef struct { u16 f0; u16 b0 : 1; } Self02231994;

extern int Ov002_TryDestroyFirstTarget(Self02231994 *self);
extern void Ov002_SendDeckTopToGrave(int a, int b, int c);

int Ov002_ResolveAssaultOnGHQ(Self02231994 *self) {
    if (CE288->f_5a8 == 0x7f)
        goto case_7f;
    if (CE288->f_5a8 != 0x80)
        goto default_case;
    return Ov002_TryDestroyFirstTarget(self) != 0 ? 0x7f : 0;
case_7f:
    Ov002_SendDeckTopToGrave(1 - self->b0, 2, 1);
    return 0;
default_case:
    return 0;
}
