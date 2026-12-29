#include "../game/object_model.h"
#include "../game/object3d.h"
#include <nitro/gx_load.h>
#include <nitro/os_cache.h>

typedef struct ListNode ListNode;

extern int List_Unlink(ListNode *node);

/* Carries out one request of Object3d_RequestPaletteMove, and tries to put the block at its new
 * place in the list. Returns 0 when no request can be carried out now. Bug of the original: for the
 * first block of a list the insert gets a null pointer. */
int Object3d_MovePendingPalette(void) {
    u32 address;
    ModelPalette *palette;
    VramBlock *block;
    VramBlock *first;
    Object3d *object = gObject3dState.objects;
    int i;

    if (!object) {
        return 0;
    }
    for (i = 0; i < gObject3dState.count; i++, object++) {
        if (!object->parent && !object->uploading && object->used && object->ready &&
            object->paletteMovePending) {
            ModelPalette *palettes = object->model.palettes;

            palette = &palettes[object->movedPalette];
            address = object->newPaletteAddress;
            DC_FlushRange(palette->colours, palette->size);
            GX_BeginLoadTexPltt();
            GX_LoadTexPltt(palette->colours, address, palette->size);
            GX_EndLoadTexPltt();
            block = TextureVram_FindPaletteByAddress(palette);
            block->address = address;
            palette->address = address;
            if (!block->prev) {
                first = 0;
            } else {
                first = block;
                while (first->prev) {
                    first = first->prev;
                }
            }
            List_Unlink((ListNode *)block);
            TextureVram_InsertByAddress(block, first);
            object->paletteMovePending = 0;
            return 1;
        }
    }
    return 0;
}
