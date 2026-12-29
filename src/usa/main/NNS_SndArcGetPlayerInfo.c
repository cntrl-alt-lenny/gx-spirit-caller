#include "../game/sequence_player.h"
#include "../game/sound_archive.h"

struct SndArcPlayerInfo *NNS_SndArcGetPlayerInfo(int idx) {
    SndArc *archive = gSndArcCurrent;
    int tableOffset = ((SndArcInfo *)archive->info)->tableOffsets[4];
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
