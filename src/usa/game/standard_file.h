/* game/standard_file.h: a stream of the C library.
 *
 * From our own matched code. The three standard streams lie in a row: gStandardInput is standard
 * input, gStdioOutputStreams standard output and then standard error. */
#ifndef GAME_STANDARD_FILE_H_
#define GAME_STANDARD_FILE_H_

#include <nitro/os_thread.h>

typedef struct StandardFile {
    int handle;          /* 0x00: 0, 1, 2 */
    unsigned int mode;   /* 0x04: bit fields, see Runtime_SetStreamOrientation */
    int unk08[5];
    char *buffer;        /* 0x1c */
    unsigned int bufferSize; /* 0x20 */
    char *position;      /* 0x24: in the buffer */
    int unk28[5];
    int (*read)(void *self, char *text, unsigned int *count);  /* 0x3c */
    int (*write)(void *self, char *text, unsigned int *count); /* 0x40 */
    int (*close)();      /* 0x44 */
    int unk48;
} StandardFile;          /* 0x4c */

#define STANDARD_BUFFER_SIZE 0x100

/* The lock of standard output. */
typedef struct {
    OSMutex mutex;
    char pad_18[0x48];
} Data021aa0d0; /* 0x60 */

extern Data021aa0d0 gRuntimeStdoutMutex;

int Runtime_SetStreamOrientation(StandardFile *standard, int value);

#endif
