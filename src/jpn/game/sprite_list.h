#ifndef GAME_SPRITE_LIST_H_
#define GAME_SPRITE_LIST_H_

#include "scene2d.h"

/* The game links sprites in reverse insertion order within each of 32 groups. Sending
 * the list copies six bytes per sprite, leaving the affine matrix words in place. */
enum { SPRITES_PER_ENGINE = 128, SPRITE_ORDERS = 32, SPRITE_END = -1 };
typedef struct {
    Sprite sprite;
    short next;
    short pad0a;
} SpriteEntry;
typedef struct {
    Sprite output[SPRITES_PER_ENGINE];
    SpriteEntry entries[SPRITES_PER_ENGINE];
    u16 count;                      /* 0xa00 */
    short first[SPRITE_ORDERS];
    u16 pada42;
    int engine;
    void (*send)(const void *sprites, unsigned int offset, u32 size);
} SpriteQueue;                      /* 0xa4c bytes */
extern SpriteQueue *gSpriteQueues[2];

extern void SpriteList_Init(int engine);
extern void SpriteList_HideAll(int engine);
extern void SpriteList_LinkEntry(int index, int order, int engine);
extern Sprite *SpriteList_GetAffine(int engine, int index);
extern void SpriteList_MakeMatrix(int scaleX, int scaleY, int angle, int *matrix);

/* Temporary hardware attributes before applying the offsets of a sprite set. */
extern Sprite gSpriteListOamBuffer[32];
extern int Layer_GetSpriteMapping(int layer);
extern int Layer_GetSpriteLayer(int engine);

typedef struct SpritePalette {
    int format, extended;
    int unk08;
    void *data;
} SpritePalette;
typedef struct SpritePaletteLocation {
    int format, extended;
    int location[3];
} SpritePaletteLocation;

extern void *SpriteFile_Load(char *path);
extern void SpriteFile_SendPalette(SpritePalette *palette, int offset, int engine,
    SpritePaletteLocation *location, int size);
extern void CellAnimation_CreateAll(AnimationBank *animations, CellBank *cells,
    CellAnimation **sprites);

#endif /* GAME_SPRITE_LIST_H_ */
