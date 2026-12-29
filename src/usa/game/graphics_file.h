#ifndef GAME_GRAPHICS_FILE_H_
#define GAME_GRAPHICS_FILE_H_

#include "scene2d.h"

/* File tags are read as little-endian words. GraphicsFile_FindBlock accepts them
 * in reading order instead, for example 'BGDT'. */
enum {
    BLOCK_PALETTE = 0x544c4150, BLOCK_BACKGROUND = 0x54444742, BLOCK_SPRITES = 0x444a424f,
    BLOCK_IMAGE = 0x45474d49        /* 'IMGE' */
};
typedef struct GraphicsFile {
    char pad00[12];
    u16 headerSize, count;
} GraphicsFile;
typedef struct {
    u32 tag;
    int length;
} GraphicsBlock;
typedef struct {
    GraphicsBlock block;
    int count;
    u16 colours[1];
} PaletteBlock;
typedef struct {
    GraphicsBlock block;
    u8 format, subformat, entrySize, pad0b;
    int mapSize;
    u16 width, height;
    int unk14, tileSize;
    union {                        /* 0x1c: entrySize selects the map width */
        u16 map[1];
        unsigned int wideMap[1];
    };
} BackgroundBlock;
typedef struct {
    GraphicsBlock block;
    u8 format, unk09, entrySize, pad0b;
    int tableSize;
    char pad10[8];
    u16 unk18, pad1a;
    int tileSize;
    char data[1];                    /* 0x20: tiles follow the word-aligned table */
} SpriteBlock;
typedef struct {                    /* BLOCK_IMAGE: a texture for the 3D engine */
    GraphicsBlock block;
    u8 format;                      /* of the hardware, IMAGE_FORMAT_4X4 is handled apart */
    u8 width, height;               /* 8 << n texels */
    u8 pad0b;
    int unk0c;
    int size;                       /* of the data, in bytes */
    char data[1];                   /* 0x14 */
} ImageBlock;
/* Texture format 5 of the hardware: compressed blocks of 4 x 4 texels, with a second table of half
 * the size that has its own place in video memory. */
#define IMAGE_FORMAT_4X4 5

extern void *GraphicsFile_FindBlock(GraphicsFile *file, u32 tag);
extern int GraphicsLoad_LoadPalette(GraphicsLoadRequest *load, PaletteBlock *palette);
extern int GraphicsLoad_LoadBackground(GraphicsLoadRequest *load, BackgroundBlock *block);
extern int GraphicsLoad_LoadSprites(GraphicsLoadRequest *load, SpriteBlock *sprites);
extern int Layer_GetSpriteMapping(int layer);
extern int Layer_GetSpriteLayer(int engine);

extern char *GraphicsFile_GetBackgroundTiles(GraphicsFile *file);
extern unsigned short *GraphicsFile_GetPalette(GraphicsFile *file);
extern int GraphicsFile_GetPaletteSize(GraphicsFile *file);
extern char *GraphicsFile_GetSpriteTiles(GraphicsFile *file);
extern void GraphicsLoad_CopyMap(const void *src, int layer, unsigned int target,
    unsigned int size);
extern int GraphicsLoad_GetMapBlockOffset(GraphicsLoadRequest *load, int x, int y);
extern void GraphicsLoad_WriteMap(GraphicsLoadRequest *load, BackgroundBlock *block);
extern int Texture_Load(GraphicsFile *file, int texture, int palette);

#endif /* GAME_GRAPHICS_FILE_H_ */
