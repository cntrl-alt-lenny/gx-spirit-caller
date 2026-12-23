#include "ov004_wifi.h"

typedef struct {
    char unk00[0x28];
    int base;
} Stream_021fde80;

extern void CARDi_ReadRom(unsigned int dma, int src, void *dst, int size, void (*callback)(void *), void *arg, int async);

int func_ov004_021fde80(void *arg, void *dst, u32 offset, u32 len)
{
    Stream_021fde80 *stream = arg;
    CARDi_ReadRom(-1, offset + stream->base, dst, len, func_ov004_021fde70, stream, 1);
    return 6;
}
