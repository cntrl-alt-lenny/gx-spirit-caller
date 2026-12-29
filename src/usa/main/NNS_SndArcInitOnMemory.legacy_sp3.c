#include "../game/sound_files.h"
#include <nitro/mi.h>

#include "../game/library_objects.h"

/* Resolve offsets in place. The memory archive requires a FAT even when other offsets are zero. */
void NNS_SndArcInitOnMemory(SndArc *archive, char *base) {
    unsigned int i;

    Copy32(base, archive, 0x30);
    archive->info = archive->infoOffset == 0 ? 0 : base + archive->infoOffset;
    archive->fat = archive->fatOffset == 0 ? 0 : (SndArcFat *)(base + archive->fatOffset);
    archive->symbols = archive->symbolOffset == 0 ? 0 : base + archive->symbolOffset;
    for (i = 0; i < ((SndArcFat *)archive->fat)->count; i++) {
        SndArcFile *file = &((SndArcFat *)archive->fat)->files[i];
        unsigned int offset = file->offset;

        file->address = offset == 0 ? 0 : base + offset;
    }
    archive->fileOpen = 0;
    gSndArcCurrent = archive;
}
