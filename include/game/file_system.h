/* game/file_system.h: files and directories (FS_...). An open file is also the command that waits in
 * its archive's queue. The archive is FSArchive of <nitro/fs_archive.h>.
 *
 * Offsets are from this game's code, the names are ours. */
#ifndef GAME_FILE_SYSTEM_H_
#define GAME_FILE_SYSTEM_H_

#include <nitro/fs.h>
#include <nitro/fs_archive.h>
#include <nitro/os_thread.h>

/* The header of an archive file (NARC). */
typedef struct NarcHeader {
    unsigned int magic;
    unsigned short byteOrder, version;
    unsigned int size;
    unsigned short headerSize, blockCount;
} NarcHeader;

/* An archive file in memory, mounted by Archive_MountImage. */
struct NarcBlock;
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
    FS_ARCHIVE_LOADED = 2,
    FS_ARCHIVE_TABLES_IN_MEMORY = 4,
    FS_ARCHIVE_SUSPENDED = 8,
    FS_ARCHIVE_RUNNING = 0x10,           /* between BEGIN and END */
    FS_ARCHIVE_CANCEL = 0x20,            /* a file of the queue has FS_FILE_CANCEL */
    FS_ARCHIVE_SUSPEND_REQUESTED = 0x40,
    /* set from the dispatch of a command without FS_FILE_SYNC until it ends */
    FS_ARCHIVE_ASYNC_WAIT = 0x100,
    /* the same for one with it; also set by FSi_ReadTable until its read ends */
    FS_ARCHIVE_SYNC_WAIT = 0x200
};

/* Where a directory is being read. */
typedef struct {
    FSArchive *archive;
    unsigned short dirId;  /* 0x4 */
    unsigned short fileId; /* 0x6: of the next file */
    unsigned int position; /* 0x8: in the table of names */
} FsDirPosition;           /* 0xc bytes */

/* One entry that was read from a directory. */
typedef struct {
    union {
        FsDirPosition dir;   /* a directory: where to read it */
        struct {
            FSArchive *archive;
            unsigned int fileId;
        } file;
    } id;
    int isDirectory;         /* 0x0c */
    int nameLength;          /* 0x10 */
    char name[0x80];         /* 0x14: the length has 7 bits */
} FsDirEntry;

/* A place in a table of an archive, for FSi_ReadTable. */
typedef struct FsTableCursor {
    FSArchive *archive;
    unsigned int offset; /* moves on with each read */
} FsTableCursor;

typedef struct FsFile {
    struct FsFile *prev;    /* 0x00: in the archive's queue */
    struct FsFile *next;    /* 0x04 */
    FSArchive *archive;     /* 0x08 */
    volatile unsigned int flags; /* 0x0c: FS_FILE_... */
    int command;            /* 0x10: FS_COMMAND_... */
    int result;             /* 0x14: FS_RESULT_... */
    OSThreadQueue queue;    /* 0x18: waiting for the command */
    union {
        struct {
            unsigned int id;
            unsigned int top;    /* 0x24: where the file starts in the archive */
            unsigned int bottom; /* 0x28: and ends */
            unsigned int position; /* 0x2c */
        } file;
        struct {
            FsDirPosition next;  /* 0x20 */
            unsigned int parent; /* 0x2c: its number; for the root, the number of directories */
        } directory;
    } open;                 /* 0x20 */
    union {
        struct {
            void *buffer;
            int requested;   /* 0x34 */
            int size;        /* 0x38: cut at the end of the file */
        } io;                /* READ and WRITE */
        struct {
            unsigned int top;    /* 0x30 */
            unsigned int bottom; /* 0x34 */
            unsigned int id;     /* 0x38 */
        } openDirect;
        FsFileId openById;
        FsDirPosition seekDir;
        struct {
            FsDirEntry *entry;
            int skipName;        /* 0x34 */
        } readDir;
        int unk30[6];
    } arg;                  /* 0x30 */
} FsFile;                   /* 0x48 bytes */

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
    unsigned int flags : 8;       /* bit 0: compressed */
    int processor;                /* 0x20 */
    unsigned int fileTop;         /* 0x24 */
    unsigned int fileSize;        /* 0x28 */
} FsOverlayInfo;

#define FS_OVERLAY_ENTRY_SIZE 0x20 /* of the table on the card */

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

#endif /* GAME_FILE_SYSTEM_H_ */
