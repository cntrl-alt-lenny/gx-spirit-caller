/* game/standard_file.h: a stream of the C library.
 *
 * From our own matched code. The three standard streams lie in a row: gStandardInput is standard
 * input, gStdioOutputStreams standard output and then standard error. */
#ifndef GAME_STANDARD_FILE_H_
#define GAME_STANDARD_FILE_H_

#include <nitro/os_thread.h>

typedef struct StandardFile {
    int handle;          /* 0x00: 0, 1, 2 */
    union {
        unsigned int mode;
        struct {
            unsigned int : 2, access : 3, buffering : 2, kind : 3, orientation : 2, binary : 1, : 19;
        };
    };
    union {
        int unk08[5];
        struct {
            unsigned int action : 3, : 29;
            unsigned char unk0c, error;
            char pad0e[10];
            int offset;
        };
    };
    char *buffer;        /* 0x1c */
    unsigned int bufferSize; /* 0x20 */
    char *position;      /* 0x24: in the buffer */
    union {
        int unk28[5];
        struct {
            union { int count; unsigned int available, writeCount; };
            int alignmentMask, unk30, bufferOffset, unk38;
        };
    };
    int (*read)(void *self, char *text, unsigned int *count);  /* 0x3c */
    int (*writeBuffer)(int handle, char *buffer, unsigned int *count, int arg); /* 0x40 */
    int (*close)();      /* 0x44 */
    int writeArg;        /* 0x48: the last argument of writeBuffer */
} StandardFile;          /* 0x4c */

/* The flush loop walks the three adjacent stream labels from standard input. */
extern StandardFile gStandardInput;

#define STANDARD_BUFFER_SIZE 0x100

/* The lock of standard output. */
typedef struct {
    OSMutex mutex;
    char pad_18[0x48];
} Data021a9ff0; /* 0x60 */

extern Data021a9ff0 gRuntimeStdoutMutex;

int Runtime_SetStreamOrientation(StandardFile *standard, int value);

extern int Runtime_FlushAllStreams(void);
extern int Runtime_FlushStream(StandardFile *p);
extern int __flush_buffer(StandardFile *stream, unsigned int *out);
extern void __prep_buffer(volatile StandardFile *p);
extern int sys_readc(void);

extern StandardFile gStdioOutputStreams[2];    /* standard output followed by standard error */

#endif
