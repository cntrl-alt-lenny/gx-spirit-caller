#include <nitro/gx_load.h>
#include <nitro/os_cache.h>

#include "../game/object3d.h"

typedef struct ListNode ListNode;
extern int List_Unlink(ListNode *node);
extern VramBlock *TextureVram_FindTextureByAddress(ModelTexture *query);

/* Move one texture and put its block back into address order. */
int Object3d_MovePendingTexture(void) {
    unsigned int address;
    ModelTexture *texture;
    VramBlock *block;
    VramBlock *first;
    Object3d *object = gObject3dState.objects;
    int i;

    if (!object) {
        return 0;
    }
    for (i = 0; i < gObject3dState.count; i++, object++) {
        if (!object->parent && !object->uploading && object->used &&
            object->ready && object->textureMovePending) {
            ModelTexture *base = object->model.textures;

            texture = &base[object->movedTexture];
            address = object->newTextureAddress;
            DC_FlushRange(texture->pixels, texture->pixelBytes);
            GX_BeginLoadTex();
            GX_LoadTex(texture->pixels, address, texture->pixelBytes);
            if (texture->format == TEXTURE_FORMAT_COMPRESSED) {
                GX_LoadTex(texture->extra, (address >> 1) + 0x20000, texture->extraBytes);
            }
            GX_EndLoadTex();
            block = TextureVram_FindTextureByAddress(texture);
            block->address = address;
            texture->address = address;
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
            object->textureMovePending = 0;
            return 1;
        }
    }
    return 0;
}
