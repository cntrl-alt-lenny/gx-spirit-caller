#ifndef GAME_SPRITE_CELL_H_
#define GAME_SPRITE_CELL_H_

typedef struct Sprite {
    union {
        unsigned int attr01;
        struct { unsigned short attr0, attr1; };
        struct {
            unsigned int y : 8, affineMode : 2, mode : 2, mosaic : 1, colours256 : 1, : 2;
            unsigned int x : 9, : 7;
        };
    };
    union {
        struct {
            unsigned short attr2;
            unsigned short affine;
        };
        struct {
            unsigned int tile : 10, priority : 2, palette : 4, : 16;
        };
    };
} Sprite;

typedef struct {
    unsigned short attr0, attr1, attr2;
} CellPart;
typedef struct SpriteCell {
    unsigned short count, flags;
    CellPart *parts;
} SpriteCell;

typedef struct {
    int a, b, c, d;
} SpriteMatrix;

unsigned int NNS_G2dMakeCellToOams(Sprite *out, unsigned int count, const SpriteCell *cell,
        const SpriteMatrix *matrix, const int offset[2], unsigned short idx, int dbl);

#endif
