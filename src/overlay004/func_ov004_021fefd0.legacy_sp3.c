#include "ov004_wifi.h"

struct S { int pad0; int f4; int f8; int fc; };

struct Obj021fefd0 {
    char pad_00[0x20];
    struct S s;
};

extern void func_02081648(struct S *a0, int x, int y, int a3, int flags, int a5);

void func_ov004_021fefd0(struct Obj021fefd0 *obj, int x, int y, int a3, int flags, int a5)
{
    func_02081648(&obj->s, x, y, a3, flags, a5);
}
