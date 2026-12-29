#ifndef GAME_FS_FILE_H_
#define GAME_FS_FILE_H_

#include <nitro/fs.h>
#include <nitro/fs_queue.h>
#include <nitro/os_thread_queue.h>

/* Where a directory is being read. */
typedef struct {
    struct FSArchive *archive;
    unsigned short dirId;  /* 0x4 */
    unsigned short fileId; /* 0x6: of the next file */
    unsigned int position; /* 0x8: in the table of names */
} FsDirPosition;           /* 0xc bytes */

/* One entry that was read from a directory. */
typedef struct {
    union {
        FsDirPosition dir;   /* a directory: where to read it */
        struct {
            struct FSArchive *archive;
            unsigned int fileId;
        } file;
    } id;
    int isDirectory;         /* 0x0c */
    int nameLength;          /* 0x10 */
    char name[0x80];         /* 0x14: the length has 7 bits */
} FsDirEntry;

/* A place in a table of an archive, for FSi_ReadTable. */
typedef struct FsTableCursor {
    struct FSArchive *archive;
    unsigned int offset; /* archive offset, including the table base */
} FsTableCursor;

typedef struct {
    FsDirPosition start;
    const unsigned char *path;
    int directory;
    void *out;
} FsFindRequest;

typedef struct {
    char *buffer;
    unsigned long capacity;
    unsigned short size, dirId;
} FsPathOutput;

typedef struct FsFile {
    union {
        FsQueueLink link;
        struct {
            struct FsFile *prev;
            struct FsFile *next;
        };
    };
    struct FSArchive *archive;     /* 0x08 */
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
        FsFindRequest find;
        FsPathOutput build;
        int unk30[6];
    } arg;                  /* 0x30 */
} FsFile;                   /* 0x48 bytes */

extern int File_Read(FsFile *file, void *dst, int length);

#endif
