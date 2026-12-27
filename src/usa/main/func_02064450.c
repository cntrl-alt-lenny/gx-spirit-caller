#include <nitro/types.h>

extern void Gt2_CloseAllConnections(void *);
extern s32 func_02061e14(void *self);
extern void Gt2_FreeSocket(void *self);

void func_02064450(void *a0) {
    if (*(s32 *)((u8 *)a0 + 0x18) != 0) {
        return;
    }
    *(s32 *)((u8 *)a0 + 0x18) = 1;
    Gt2_CloseAllConnections(a0);
    if (func_02061e14(a0) == 0) {
        return;
    }
    Gt2_FreeSocket(a0);
}
