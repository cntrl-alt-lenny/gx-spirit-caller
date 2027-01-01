/* game/file_system.h: files and directories (FS_...). An open file is also the command that waits in
 * its archive's queue. The archive is FSArchive of <nitro/fs_archive.h>.
 *
 * Offsets are from this game's code, the names are ours. */
#ifndef GAME_FILE_SYSTEM_H_
#define GAME_FILE_SYSTEM_H_

#include <nitro/fs.h>
#include <nitro/fs_archive.h>
#include <nitro/os_thread.h>

typedef struct {
    unsigned int offset;
    unsigned int length;
} RomRegion;

extern int gFsDefaultDmaNo;
extern RomRegion gFsArm9OverlayTable;
extern RomRegion gFsArm7OverlayTable;

/* The header of an archive file (NARC). */
typedef struct NarcHeader {
    unsigned int magic;
    unsigned short byteOrder, version;
    unsigned int size;
    unsigned short headerSize, blockCount;
} NarcHeader;

typedef struct NarcBlock {
    unsigned int magic;
    int size; /* with these two words */
} NarcBlock;

/* An archive file in memory, mounted by Archive_MountImage. */
typedef struct MountedArchive {
    FSArchive archive;
    NarcHeader *file;      /* 0x5c */
    struct NarcBlock *fat; /* 0x60 */
    char *image;           /* 0x64 */
} MountedArchive;          /* 0x68 bytes */

/* FsFile.command, the index into gFsCommandHandlers. An archive's own function also gets BEGIN when
 * a run of commands starts and END when it stops, each only if modeBits asks for it. Suspending the
 * archive stops a run too. */
enum {
    FS_COMMAND_READ,
    FS_COMMAND_WRITE,
    FS_COMMAND_SEEK_DIR,
    FS_COMMAND_READ_DIR,
    FS_COMMAND_FIND_PATH,
    FS_COMMAND_BUILD_PATH,
    FS_COMMAND_OPEN_BY_ID,
    FS_COMMAND_OPEN_DIRECT,
    FS_COMMAND_CLOSE,
    FS_COMMAND_BEGIN,
    FS_COMMAND_END,
    FS_COMMAND_NONE = 14 /* a file that is not open */
};

/* FsFile.result, and what the functions of an archive return */
enum {
    FS_RESULT_OK = 0,
    FS_RESULT_FAILED = 1,
    FS_RESULT_WAITING = 2, /* FSi_SendCommand puts it there until the command is done */
    FS_RESULT_CANCELLED = 3,
    FS_RESULT_ASYNC = 6 /* started, FS_NotifyArchiveAsyncEnd follows */
};

/* FsFile.flags */
enum {
    FS_FILE_BUSY = 1,      /* in a queue */
    FS_FILE_CANCEL = 2,    /* to be taken out of the queue */
    FS_FILE_SYNC = 4,      /* the caller waits for the command and runs it itself */
    FS_FILE_RUNNING = 8, /* FSi_ExecuteAsyncCommand runs it */
    FS_FILE_IS_FILE = 0x10,
    FS_FILE_IS_DIR = 0x20,
    FS_FILE_TURN = 0x40    /* its turn has come */
};

/* FSArchive.flags */
enum {
    FS_ARCHIVE_REGISTERED = 1,           /* it has a name and is in the list of archives */
    FS_ARCHIVE_LOADED = 2,
    FS_ARCHIVE_TABLES_IN_MEMORY = 4,
    FS_ARCHIVE_SUSPENDED = 8,
    FS_ARCHIVE_RUNNING = 0x10,           /* between BEGIN and END */
    FS_ARCHIVE_CANCEL = 0x20,            /* a file of the queue has FS_FILE_CANCEL */
    FS_ARCHIVE_SUSPEND_REQUESTED = 0x40,
    FS_ARCHIVE_UNLOADING = 0x80,         /* FS_UnloadArchive runs: no new commands */
    /* set from the dispatch of a command without FS_FILE_SYNC until it ends */
    FS_ARCHIVE_ASYNC_WAIT = 0x100,
    /* the same for one with it; also set by FSi_ReadTable until its read ends */
    FS_ARCHIVE_SYNC_WAIT = 0x200
};

#include "fs_file.h"

extern FsDirPosition gFsCurrentDir;

/* The functions of an archive, in FSArchive.callbackA to callbackC and procHandler. They return
 * FS_RESULT_... */
typedef int FsArchiveRead(FSArchive *archive, void *dst, unsigned int offset, int size);
typedef int FsArchiveWrite(FSArchive *archive, const void *src, unsigned int offset, int size);
typedef int FsArchiveProc(FsFile *file, int command);

/* An entry of the overlay table as the card has it, then what FS_LoadOverlayInfo adds. */
typedef struct FsOverlayInfo {
    unsigned int id;
    unsigned char *ramStart;
    unsigned int ramSize;         /* 0x08 */
    unsigned int bssSize;
    void (**sinitStart)(void);    /* 0x10 */
    void (**sinitEnd)(void);
    unsigned int fileId;          /* 0x18 */
    unsigned int packedSize : 24; /* 0x1c: of the compressed file */
    unsigned int flags : 8;       /* FS_OVERLAY_... */
    int processor;                /* 0x20 */
    unsigned int fileTop;         /* 0x24 */
    unsigned int fileSize;        /* 0x28 */
} FsOverlayInfo;

#define FS_OVERLAY_ENTRY_SIZE 0x20 /* of the table on the card */

#define FS_OVERLAY_PACKED 1
#define FS_OVERLAY_HAS_DIGEST 2    /* checked when the program came without a card */

int FS_LoadArchive(FSArchive *archive, unsigned int image, unsigned int fatOffset,
    unsigned int fatSize, unsigned int nameOffset, unsigned int nameSize, void *readFunc,
    void *writeFunc);
FsFile *FSi_NextCommand(FSArchive *archive);
void FSi_ExecuteAsyncCommand(FsFile *self);
int FSi_ReadTable(FsTableCursor *cursor, void *dst, int size);
FsArchiveRead FSi_ReadMemCallback;
FsArchiveWrite FSi_WriteMemCallback;
FsArchiveRead FSi_ReadMemoryCore;
FsArchiveRead FSi_ReadRomCallback;
FsArchiveProc FSi_EmptyArchiveProc;
FsArchiveProc FSi_RomArchiveProc;
void FS_SetArchiveProc(FSArchive *archive, FsArchiveProc *proc, unsigned int modeBits);
void FS_NotifyArchiveAsyncEnd(FSArchive *archive, int result);
void FSi_OnRomReadDone(void *archive);
/* With `dir` it looks for a directory, else for a file, whose archive and number go to `fileId`. */
int FSi_FindPath(FsFile *file, const unsigned char *name, void *fileId, FsDirPosition *dir);
int Fs_OpenDirectoryByRecord(FsFile *file, FsDirPosition *dir);

extern void FS_ClearOverlayImage(FsOverlayInfo *r);
extern int FS_ConvertPathToFileID(FsFileId *id, const char *path);
extern void FS_EndOverlay(FsOverlayInfo *range);
extern FSArchive *FS_FindArchive(const char *name, int length);
extern FsFileId FS_GetOverlayFileID(const FsOverlayInfo *info);
extern void FS_InitArchive(FSArchive *archive);
extern unsigned int FS_LoadArchiveTables(FSArchive *archive, void *tables, unsigned int limit);
extern int FS_LoadOverlayInfo(FsOverlayInfo *info, int processor, unsigned int id);
extern int FS_OpenFileDirect(FsFile *file, FSArchive *archive, int start, int end, int a4);
extern int FS_OpenFileFast(FsFile *file, FsFileId id);
extern int FS_RegisterArchiveName(FSArchive *archive, const char *name, int length);
extern void FS_ReleaseArchiveName(FSArchive *archive);
extern int FS_ResumeArchive(FSArchive *archive);
extern void FS_StartOverlay(FsOverlayInfo *p);
extern int FS_StopOverlay(FsOverlayInfo *x);
extern int FS_SuspendArchive(FSArchive *archive);
extern int FS_UnloadArchive(FSArchive *archive);
extern int FS_WaitAsync(FsFile *dev);
extern int FSi_CompareDigest(const unsigned long *expected, const unsigned char *data, int size);
extern int FSi_ExecuteSyncCommand(FsFile *file);
extern unsigned int FSi_GetPackedName(const char *s, int n);
extern int FSi_LoadOverlayInfoCore(FsOverlayInfo *info, int processor, unsigned int id,
    FSArchive *archive, unsigned int arm9Offset, unsigned int arm9Size, unsigned int arm7Offset,
    unsigned int arm7Size);
extern int FSi_ReadFileCore(FsFile *self, int buffer, int size, int async);
extern void FSi_SeekDirDirect(void *file, s32 dirId);
extern int FSi_StrNICmp(const unsigned char *a, const unsigned char *b, unsigned int n);
extern int Fs_RejectEmptyArchiveRead(void);
extern int Fs_RejectRomWrite(void);

#endif /* GAME_FILE_SYSTEM_H_ */
