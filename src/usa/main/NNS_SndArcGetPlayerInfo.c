#include "../game/sound_archive.h"

typedef struct {
    int count;
    int entry[1];
} RelTable;

typedef struct {
    char _pad[0x08];
    int rel[8];
} Hdr;

struct SndArcPlayerInfo;
struct SndArcPlayerInfo *NNS_SndArcGetPlayerInfo(int idx) {
    SndArc *archive = gSndArcCurrent;
    int tableOffset = ((Hdr *)archive->info)->rel[4];
    RelTable *table;
    int entryOffset;
    void *result;

    if (tableOffset == 0) {
        table = 0;
    } else {
        table = (RelTable *)((char *)archive->info + tableOffset);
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
    entryOffset = table->entry[idx];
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
