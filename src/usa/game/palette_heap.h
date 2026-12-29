#ifndef GAME_PALETTE_HEAP_H_
#define GAME_PALETTE_HEAP_H_

typedef struct {
    unsigned int cur;
    volatile unsigned int end;
    unsigned int size;
} PaletteHeap;

extern PaletteHeap gGfdFrmPlttVramState;

#endif /* GAME_PALETTE_HEAP_H_ */
