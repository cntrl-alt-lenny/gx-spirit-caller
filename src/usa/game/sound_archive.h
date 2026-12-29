#ifndef GAME_SOUND_ARCHIVE_H_
#define GAME_SOUND_ARCHIVE_H_

#include <nitro/fs.h>

/* An open sound archive. */
typedef struct {
    unsigned char header[0x10]; /* the first 0x30 bytes are read from the file */
    int symbolOffset;           /* 0x10 */
    int symbolSize;
    int infoOffset; /* 0x18 */
    int infoSize;
    int fatOffset; /* 0x20 */
    int fatSize;
    unsigned char unk28[8];
    int fileOpen;           /* 0x30 */
    unsigned char file[0x48]; /* 0x34: an open file */
    FsFileId fileId;          /* 0x7c */
    void *fat;                /* 0x84 */
    void *symbols;
    void *info;
} SndArc; /* 0x90 bytes */

extern SndArc *gSndArcCurrent;
SndArc *NNS_SndArcSetCurrent(SndArc *archive);

/* Both sets of offsets are relative to the start of archive->info. */
typedef struct {
    char pad00[8];
    int tableOffsets[8];
} SndArcInfo;

typedef struct {
    int count;
    int entryOffsets[1];   /* count offsets, zero for a missing entry */
} SndArcInfoTable;

extern SndArc gSoundArchive;

#endif
