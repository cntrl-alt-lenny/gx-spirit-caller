#include <nitro/os_cache.h>
#include "../game/download_play.h"

/* Writes the packet back from the cache and sends it to the children in `aids`. */
int Mb_SendPacket(int size, int aids, void *packet) {
    DC_FlushRange(packet, (size + 0x1f) & ~0x1f);
    DC_WaitWriteBufferEmpty();
    return MBi_SendMP(packet, size, aids);
}
