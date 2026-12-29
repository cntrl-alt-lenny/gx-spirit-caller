#ifndef GAME_PICTURE_DATA_H
#define GAME_PICTURE_DATA_H

/* The data of a picture block, after the block's header. */
typedef struct {
    unsigned short unk00, unk02;
    int unk04;
    unsigned int mappingFlags;
    int unkc;
    int dataSize;
    union {
        unsigned int offset;        /* from the start of this record in the file */
        void *data;                 /* after G2d_ResolvePictureData */
    };
} PictureData;

#endif
