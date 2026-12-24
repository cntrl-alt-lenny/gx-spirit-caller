/* GraphicsLoad_CopyMap: copies a map to a background layer. `target` is an offset in the memory of the
 * layer, or an address if one of its upper 12 bits is set. Layer 4 has no
 * case here. */
#include <nitro/gx_load.h>
#include <nitro/mi.h>
#include <nitro/os_cache.h>

extern void func_0208fbe0(const void *src, unsigned int offset, unsigned int size);
extern void GX_LoadBG1Scr(const void *src, unsigned int offset, unsigned int size);
extern void GX_LoadBG2Scr(const void *src, unsigned int offset, unsigned int size);
extern void GXS_LoadBG0Scr(const void *src, unsigned int offset, unsigned int size);
extern void GXS_LoadBG1Scr(const void *src, unsigned int offset, unsigned int size);
extern void func_0208f9d8(const void *src, unsigned int offset, unsigned int size);
extern void func_0208f908(const void *src, unsigned int offset, unsigned int size);

void GraphicsLoad_CopyMap(const void *src, int layer, unsigned int target, unsigned int size) {
    if (target & 0xfff00000) {
        MIi_CpuCopy16(src, (void *)target, size);
        return;
    }
    DC_FlushRange(src, size);
    switch (layer) {
    case 0: func_0208fbe0(src, target, size); break;
    case 1: GX_LoadBG1Scr(src, target, size); break;
    case 2: GX_LoadBG2Scr(src, target, size); break;
    case 3: GX_LoadBG3Scr(src, target, size); break;
    case 5: GXS_LoadBG0Scr(src, target, size); break;
    case 6: GXS_LoadBG1Scr(src, target, size); break;
    case 7: func_0208f9d8(src, target, size); break;
    case 8: func_0208f908(src, target, size); break;
    }
}
