#ifndef GAME_SPRITE_PALETTE_H_
#define GAME_SPRITE_PALETTE_H_

typedef struct SpritePalette {
    int format, extended;
    unsigned int size;              /* colour data in bytes */
    union {
        unsigned int dataOffset; /* from the start of the palette block */
        void *data;
    };
} SpritePalette;
typedef struct SpritePaletteLocation {
    int format, extended;
    int location[3];
} SpritePaletteLocation;

#endif
