/*
 * nitro/fs_archive.h — the descriptor of a file archive (FSArchive).
 *
 * Derived from this game's own code, not copied from an external reference.
 * `Fs_InitRomArchive` sets up the archive of the game card: with a card it gets the ROM reader,
 * without one a reader that fails and an archive function for every command.
 * Field roles:
 *   +0x00 name, next, prev -- FS_RegisterArchiveName
 *   +0x0c syncQueue -- the thread of a synchronous command sleeps here until its read ends
 *         (FSi_ReadTable)
 *   +0x14 waitQueue -- woken when the archive is suspended (FSi_NextCommand)
 *   +0x1c flags (FS_ARCHIVE_... of game/file_system.h)
 *   +0x24 pendingList -- the queue of files with a command
 *   +0x28 mapBase -- the image, when it is in memory
 *   +0x2c/+0x30 region1Ptr/Size (the file table), +0x34/+0x38 region2Ptr/Size (the names)
 *   +0x3c/+0x40 fatOffset/nameOffset -- the tables' places in the image
 *   +0x44 tableBuffer -- what FS_LoadArchiveTables was given
 *   +0x48/+0x4c the read and write functions
 *   +0x50 callbackC -- reads the tables: the read function, or FSi_ReadMemoryCore
 *   +0x54 procHandler -- the archive's own function
 *   +0x58 modeBits -- the commands that procHandler gets
 */

#ifndef NITRO_FS_ARCHIVE_H_
#define NITRO_FS_ARCHIVE_H_

#include <nitro/types.h>
#include <nitro/fs_queue.h>
#include <nitro/os_thread.h>

#ifdef __cplusplus
extern "C" {
#endif


typedef struct FSArchive {
    u32            name;         /* +0x00: packed */
    struct FSArchive *next;      /* +0x04: in the list of archives */
    struct FSArchive *prev;      /* +0x08 */
    OSThreadQueue  syncQueue;    /* +0x0c: waiting for the read of a synchronous command */
    OSThreadQueue  waitQueue;    /* +0x14: blocked threads */
    vu32           flags;        /* +0x1c */
    union {
        FsQueueLink queueHead;   /* +0x20: FSi_SendCommand appends here */
        struct {
            void *pad_20;
            void *pendingList;   /* +0x24 */
        };
    };
    void          *mapBase;      /* +0x28 */
    void          *region1Ptr;   /* +0x2c */
    u32            region1Size;  /* +0x30 */
    void          *region2Ptr;   /* +0x34 */
    u32            region2Size;  /* +0x38 */
    u32            fatOffset;    /* +0x3c */
    u32            nameOffset;   /* +0x40 */
    void          *tableBuffer;  /* +0x44: 0 while the tables are not loaded */
    void          *callbackA;    /* +0x48 */
    void          *callbackB;    /* +0x4c */
    void          *callbackC;    /* +0x50 */
    void          *procHandler;  /* +0x54 */
    s32            modeBits;     /* +0x58 */
} FSArchive;                     /* 0x5c (92) bytes */


#ifdef __cplusplus
}
#endif

#endif /* NITRO_FS_ARCHIVE_H_ */
