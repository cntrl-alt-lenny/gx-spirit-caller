#ifndef GAME_VRAM_CALLBACKS_H_
#define GAME_VRAM_CALLBACKS_H_

typedef unsigned int (*TextureAllocate)(unsigned int size, unsigned int mode, int unused);
typedef int (*TextureRelease)(unsigned int key);
typedef unsigned int (*PaletteAllocate)(unsigned int size, int flag, int direction);
typedef int (*PaletteRelease)(unsigned int key);

extern TextureAllocate gNNS_GfdTexVramAllocFunc;
extern TextureRelease gGfdFreeTexVramFunc;
extern PaletteAllocate gGfdPlttVramAlloc;
extern PaletteRelease gGfdFreePlttVram;

extern unsigned int Vram_RejectTextureAllocation(unsigned int size, unsigned int mode, int unused);
extern int Vram_RejectTextureFree(unsigned int key);
extern unsigned int Vram_RejectPaletteAllocation(unsigned int size, int flag, int direction);
extern int Vram_RejectPaletteFree(unsigned int key);

#endif /* GAME_VRAM_CALLBACKS_H_ */
