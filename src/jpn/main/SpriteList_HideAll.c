/* SpriteList_HideAll: fills the first 0x400 bytes of buffer 1 or 2 with the 32-bit number 0xc0. */
#include <nitro/mi.h>

typedef struct {
    void *first;
    void *second;
} Buffers;
extern Buffers data_02103c8c;

void SpriteList_HideAll(int which) {
    void *buffer;
    switch (which) {
    case 1: buffer = data_02103c8c.first; break;
    case 2: buffer = data_02103c8c.second; break;
    default: buffer = 0; break;
    }
    MIi_CpuClearFast(0xc0, buffer, 0x400);
}
