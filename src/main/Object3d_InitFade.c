#include <nitro/mi.h>

extern char data_02186a58[];

void Object3d_InitFade(void) {
    Fill32(0, data_02186a58, 0x10);
}
