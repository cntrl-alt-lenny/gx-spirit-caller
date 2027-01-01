#include "game/texture_vram.h"
#include "game/object3d.h"
#include <nitro/gx_load.h>
#include <nitro/os_cache.h>

extern unsigned int TextureVram_FindTextureSpace(ModelTexture *texture);
extern unsigned int TextureVram_FindPaletteSpace(ModelPalette *q);
extern void TextureVram_FatalErrorStub(void);

/* Does the next queued upload: takes a block that already holds the same data, or finds space
 * (or the address of a pending move), then copies the data to video memory. Returns 0 when there
 * is nothing to do or no block is free. */
int TextureVram_ProcessUpload(void) {
    TextureVram *vram = &gTextureVram;
    VramUpload *upload;

    if (vram->uploadCount == 0) {
        return 0;
    }
    if (vram->nextUpload == vram->firstUpload) {
        return 0;
    }
    upload = &vram->uploads[vram->firstUpload];
    if (upload->object != 0) {
        switch (upload->kind) {
        case VRAM_KIND_TEXTURE: {
            ModelTexture *item = upload->item;

            if (!upload->useExistingAddress) {
                VramBlock *block = TextureVram_FindReusableTexture(item);

                if (block != 0) {
                    if (upload->acquire) {
                        if (!TextureVram_AcquireBlock(item, block, VRAM_KIND_TEXTURE, 0, 0)) {
                            return 0;
                        }
                    }
                    break;
                } else {
                    u32 address;
                    Object3d *object = upload->object;

                    if (object->textureMovePending &&
                        object->movedTexture == item - object->model.textures) {
                        address = object->newTextureAddress;
                        if (upload->clearMove) {
                            object->textureMovePending = 0;
                        }
                    } else {
                        address = TextureVram_FindTextureSpace(item);
                    }
                    if (address == 0x80000) {
                        TextureVram_FatalErrorStub();
                        for (;;) {
                        }
                    }
                    item->address = address;
                    if (upload->acquire) {
                        if (!TextureVram_AcquireBlock(item, 0, VRAM_KIND_TEXTURE, 0, 0)) {
                            return 0;
                        }
                    }
                }
            }
            DC_FlushRange(upload->source, upload->size);
            GX_BeginLoadTex();
            /* The palette index data of a compressed texture: half the size, in the second
             * block of video memory, for textures of the first or the third block. */
            if (upload->compressedExtra) {
                if (item->address < 0x20000) {
                    GX_LoadTex(upload->source, (item->address >> 1) + 0x20000, upload->size);
                } else {
                    GX_LoadTex(upload->source, ((item->address - 0x40000) >> 1) + 0x30000,
                        upload->size);
                }
            } else {
                GX_LoadTex(upload->source, item->address + upload->offset, upload->size);
            }
            GX_EndLoadTex();
            break;
        }
        case VRAM_KIND_PALETTE: {
            ModelPalette *item = upload->item;

            if (!upload->useExistingAddress) {
                VramBlock *block = TextureVram_FindReusablePalette(item);

                if (block != 0) {
                    if (upload->acquire) {
                        if (!TextureVram_AcquireBlock(item, block, VRAM_KIND_PALETTE, 0, 0)) {
                            return 0;
                        }
                    }
                    break;
                } else {
                    u32 address;
                    Object3d *object = upload->object;

                    if (object->paletteMovePending &&
                        object->movedPalette == item - object->model.palettes) {
                        address = object->newPaletteAddress;
                        if (upload->clearMove) {
                            object->paletteMovePending = 0;
                        }
                    } else {
                        address = TextureVram_FindPaletteSpace(item);
                    }
                    if (address == 0x80000) {
                        TextureVram_FatalErrorStub();
                        for (;;) {
                        }
                    }
                    item->address = address;
                    if (upload->acquire) {
                        if (!TextureVram_AcquireBlock(item, 0, VRAM_KIND_PALETTE, 0, 0)) {
                            return 0;
                        }
                    }
                }
            }
            DC_FlushRange(upload->source, upload->size);
            GX_BeginLoadTexPltt();
            GX_LoadTexPltt(upload->source, item->address + upload->offset, upload->size);
            GX_EndLoadTexPltt();
            break;
        }
        default:
            return 0;
        }
    }
    vram->uploadCount--;
    if (upload->object != 0) {
        upload->object->uploadCount--;
        if (upload->object->uploadCount == 0) {
            upload->object->uploading = 0;
        }
    }
    vram->firstUpload++;
    if (vram->firstUpload >= sizeof(vram->uploads) / sizeof(vram->uploads[0])) {
        vram->firstUpload = 0;
    }
    return 1;
}
