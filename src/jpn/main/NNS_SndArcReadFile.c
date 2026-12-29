#include "../game/sound_files.h"
#include <nitro/fs.h>

#include "../game/library_objects.h"

int NNS_SndArcReadFile(unsigned int file, void *dst, unsigned int size, int offset) {
    SndArc *archive = gSndArcCurrent;
    SndArcFat *fat = archive->fat;
    SndArcFile *entry;
    unsigned int available;

    if (file >= fat->count) {
        return -1;
    }
    entry = &fat->files[file];
    available = entry->size - offset;
    if (size > available) {
        size = available;
    }
    if (FS_SeekFile(archive->file, entry->offset + offset, 0) == 0) {
        return -1;
    }
    return FS_ReadFile(archive->file, dst, size);
}
