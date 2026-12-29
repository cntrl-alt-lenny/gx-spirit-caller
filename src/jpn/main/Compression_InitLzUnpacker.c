#include "../game/file_io.h"
#include "../game/memory.h"

/* `header` is the first word of the compressed file: its upper 24 bits are the unpacked size. */
void Compression_InitLzUnpacker(Unpacker *unpacker, void *dst, int *header) {
    unpacker->dst = dst;
    unpacker->remaining = (unsigned int)*header >> 8;
    unpacker->flags = 0;
    unpacker->flagsLeft = 0;
    unpacker->copyStart = 0;
    unpacker->hasCopyStart = 0;
    unpacker->unk08 = 0;
    unpacker->unk0a = 0;
}
