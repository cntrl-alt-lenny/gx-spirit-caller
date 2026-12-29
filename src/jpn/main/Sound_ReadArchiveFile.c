#include "../game/file_io.h"
#include <nnsys/snd_arc_info.h>
#include "../game/library_objects.h"
#include "../game/sound.h"

extern int gSoundArchiveRomOffset;

int Sound_ReadArchiveFile(int *romBase, unsigned int id, char *dst, int size, int offset,
        int fileOffset) {
    SndArcFat *table;
    SndArcFile *file;
    unsigned int remaining;
    unsigned int start;
    unsigned int source;
    int sectorOffset;
    int requested = size;

    if (size < 0) {
        size = -size;
    }
    if (romBase == 0) {
        romBase = &gSoundArchiveRomOffset;
    }
    if (((id >> 20) & 0xf) == 0xd) {
        id = gSoundWaveArcEntries[id & 0x3f].fileId;
    }
    table = ((SndArc *)NNS_SndArcGetCurrent())->fat;
    if (id >= table->count) {
        return -1;
    }
    file = &table->files[id];
    remaining = file->size - offset;
    start = (unsigned int)offset;
    if ((unsigned int)size > remaining) {
        size = remaining;
    }
    source = start + (file->offset + fileOffset);
    sectorOffset = (source + *romBase) & 0x1ff;
    if (requested < 0 && size == 0x200 && sectorOffset != 0 && (sectorOffset & 3) == 0) {
        size = 0x200 - sectorOffset;
    }
    File_ReadRomLocked(romBase, source, dst + offset, size);
    return size;
}
