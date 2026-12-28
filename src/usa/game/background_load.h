#ifndef GAME_BACKGROUND_LOAD_H_
#define GAME_BACKGROUND_LOAD_H_

/* A request to load backgrounds, sprites and palettes. */
typedef struct GraphicsLoadRequest {
    void *file;
    char *spriteData;
    int map;                        /* 0: that of the layer; -1: none */
    int tileOffset;                 /* in the memory of the layer */
    short paletteOffset;            /* -1: no palette */
    unsigned short spriteCount;
    union {
        unsigned short flags;
        struct {
            unsigned short layer : 4;
            unsigned short useExtendedPalette : 1;
            unsigned short format : 2, subformat : 2;
            unsigned short largePalette : 1, : 2, unk14 : 4;
        };
    };
    unsigned short mapWidth : 7, mapHeight : 7;
    unsigned short useArea : 1;                /* only the part of the map given below */
    unsigned short keepTiles : 1;              /* they are there already */
    union {
        int placement;
        struct {
            unsigned int x : 7, y : 7;       /* tiles */
            unsigned int extendedSlot : 3;
            unsigned int unk18 : 7, : 2, packedMap : 1, : 5;
        };
    };
    unsigned int width : 8;                  /* 32, set by GraphicsLoad_Init */
    unsigned int height : 8;
    unsigned int : 16;
    union {
        int unk20;
        int paletteBytes;           /* zero uses the whole palette */
    };
    unsigned short left : 8;
    unsigned short top : 8;
    unsigned short right : 8;
    unsigned short bottom : 8;
} GraphicsLoadRequest;                   /* 0x28 bytes */

extern int GraphicsLoad_Init(GraphicsLoadRequest *load);             /* clears a request */
extern int GraphicsLoad_Run(GraphicsLoadRequest *load);

#endif
