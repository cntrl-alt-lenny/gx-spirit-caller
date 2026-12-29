#ifndef GAME_G2D_BINARY_FILE_H
#define GAME_G2D_BINARY_FILE_H

typedef struct G2dBinaryFile {
    unsigned int tag;
    unsigned short endian;
    unsigned short version;
    unsigned int fileSize;
    unsigned short blockOff;
    unsigned short blockCount;
} G2dBinaryFile;

typedef struct {
    unsigned int tag;
    unsigned int size; /* bytes to the next block, including this header */
} G2dBlockHeader;

#endif
