/* GraphicsLoad_Init: clear a 0x28-byte object, then set two byte fields at +0x1c. */
#include <nitro/mi.h>

typedef struct {
    char pad[0x1c];
    unsigned int a : 8;
    unsigned int b : 8;
} Obj;

int GraphicsLoad_Init(Obj *o) {
    MIi_CpuClear16(0, o, 0x28);
    o->a = 0x20;
    o->b = 0x20;
    return 0;
}
