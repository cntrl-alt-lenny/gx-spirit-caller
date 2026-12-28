#include "../game/object3d.h"
#include <nitro/gx_load.h>
#include <nitro/os_cache.h>

typedef struct {
    s8 format;
    char pad01[11];
    u32 pixelBytes;
} TextureSize;

/* VramUpload with the upload flags split out. */
typedef struct {
    void *item;
    int kind;
    Object3d *object;
    u32 useExistingAddress : 1;
    u32 offset : 22;
    u32 unused : 6;
    u32 clearMove : 1;
    u32 compressedExtra : 1;
    u32 acquire : 1;
    const void *source;
    u32 size;
} Upload;

/* The first count check starts inside the upload array. */
extern struct {
    char pad[0x40];
    u16 firstUpload, nextUpload, uploadCount;
} data_0218fbe8;

extern VramBlock *TextureVram_FindReusableTexture(ModelTexture *query);
extern VramBlock *TextureVram_FindReusablePalette(ModelPalette *query);
extern int TextureVram_AcquireBlock(void *item, VramBlock *node, int kind, int locked, int notShared);
extern unsigned int TextureVram_FindTextureSpace(TextureSize *texture);
extern unsigned int TextureVram_FindPaletteSpace(ModelPalette *q);
extern void TextureVram_FatalErrorStub(void);

int TextureVram_ProcessUpload(void) {
    TextureVram *vram = &gTextureVram;
    Upload *upload;

    if (data_0218fbe8.uploadCount == 0) {
        return 0;
    }
    if (vram->nextUpload == vram->firstUpload) {
        return 0;
    }
    upload = (Upload *)&vram->uploads[vram->firstUpload];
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

                    if (object->textureMovePending && object->movedTexture == item - object->model.textures) {
                        address = object->newTextureAddress;
                        if (upload->clearMove) {
                            object->textureMovePending = 0;
                        }
                    } else {
                        address = TextureVram_FindTextureSpace((TextureSize *)item);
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
            if (upload->compressedExtra) {
                if (item->address < 0x20000) {
                    GX_LoadTex(upload->source, (item->address >> 1) + 0x20000, upload->size);
                } else {
                    GX_LoadTex(upload->source, ((item->address - 0x40000) >> 1) + 0x30000, upload->size);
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

                    if (object->paletteMovePending && object->movedPalette == item - object->model.palettes) {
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
