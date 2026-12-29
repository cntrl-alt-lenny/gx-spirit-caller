#include "../game/texture_vram.h"

#include "../game/vram_callbacks.h"

unsigned int Vram_RejectTextureAllocation(unsigned int size, unsigned int mode, int unused) { return 0; }
