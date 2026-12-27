#ifndef GAME_GRAPHICS_FILE_H_
#define GAME_GRAPHICS_FILE_H_

#include "scene2d.h"

/* File tags are read as little-endian words. GraphicsFile_FindBlock accepts them
 * in reading order instead, for example 'BGDT'. */
enum { BLOCK_PALETTE = 0x544c4150, BLOCK_BACKGROUND = 0x54444742, BLOCK_SPRITES = 0x444a424f };
typedef struct {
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
    u16 map[1];                     /* 0x1c: tiles follow the word-aligned map */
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

extern void *GraphicsFile_FindBlock(GraphicsFile *file, u32 tag);
extern int GraphicsLoad_LoadPalette(BackgroundLoad *load, PaletteBlock *palette);
extern int GraphicsLoad_LoadBackground(BackgroundLoad *load, BackgroundBlock *block);
extern int GraphicsLoad_LoadSprites(BackgroundLoad *load, SpriteBlock *sprites);
extern int Layer_GetSpriteMapping(int layer);
extern int Layer_GetSpriteLayer(int engine);

#endif /* GAME_GRAPHICS_FILE_H_ */
