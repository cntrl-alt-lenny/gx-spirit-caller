#include "../game/sound_files.h"
#include "../game/sound_archive.h"

void *NNS_SndArcGetSeqArcInfo(int idx) {
    SndArc *archive = gSndArcCurrent;
    int tableOffset = ((SndArcInfo *)archive->info)->tableOffsets[1];
    SndArcInfoTable *table;
    int entryOffset;
    void *result;

    if (tableOffset == 0) {
        table = 0;
    } else {
        table = (SndArcInfoTable *)((char *)archive->info + tableOffset);
    }
    if (table == 0) {
        return 0;
    }
    if (idx < 0) {
        return 0;
    }
    if ((unsigned int)idx >= (unsigned int)table->count) {
        return 0;
    }
    entryOffset = table->entryOffsets[idx];
    {
        char *info = (char *)archive->info;

        if (entryOffset == 0) {
            result = 0;
        } else {
            result = info + entryOffset;
        }
    }
    return result;
}
