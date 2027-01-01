#include "game/texture_vram.h"
#include <nitro/mi.h>

#include "game/object3d.h"

/* Queues a texture or palette for upload. More than 0x4000 bytes are split into entries of that
 * size; only the last one acquires the block and clears the move. A compressed texture gets one
 * more entry for its second table, which then is the one that acquires. Returns 0 when the
 * queue is full or the kind unknown. */
int TextureVram_QueueUpload(void *item, Object3d *object, int kind, int useExistingAddress) {
    VramUpload *entry = &gTextureVram.uploads[gTextureVram.nextUpload];
    ModelTexture *q = 0;
    TextureVram *g = &gTextureVram;
    u32 size;

    /* The original clears the slot even when the queue is full. */
    Fill32(0, entry, 0x18);
    if (gTextureVram.uploadCount >= 256) {
        return 0;
    }
    entry->item = item;
    entry->kind = kind;
    entry->object = object;
    entry->useExistingAddress = useExistingAddress;
    entry->acquire = 1;
    if (entry->useExistingAddress == 0) {
        object->uploading = 1;
        object->uploadCount++;
    }
    switch (entry->kind) {
    case VRAM_KIND_TEXTURE:
        q = entry->item;
        entry->source = q->pixels;
        entry->size = q->pixelBytes;
        entry->clearMove = 1;
        if (q->format == TEXTURE_FORMAT_COMPRESSED) {
            entry->clearMove = 0;
        }
        break;
    case VRAM_KIND_PALETTE: {
        ModelPalette *p = entry->item;

        entry->source = p->colours;
        entry->size = p->size;
        entry->clearMove = 1;
        break;
    }
    default:
        return 0;
    }
    g->nextUpload++;
    g->uploadCount++;
    if (g->nextUpload >= 256) {
        g->nextUpload = 0;
    }
    size = entry->size;
    if (size > 0x4000) {
        const unsigned char *start = entry->source;
        int remain = size - 0x4000;
        u32 offset = 0x4000;

        entry->acquire = 0;
        entry->size = 0x4000;
        entry->offset = 0;
        entry->clearMove = 0;
        while (remain != 0) {
            VramUpload *next = &g->uploads[g->nextUpload];

            Fill32(0, next, 0x18);
            *next = *entry;
            next->size = remain;
            next->offset = offset;
            next->clearMove = 1;
            next->source = start + offset;
            if (entry->kind == VRAM_KIND_TEXTURE && q->format == TEXTURE_FORMAT_COMPRESSED) {
                next->clearMove = 0;
            }
            if (next->size > 0x4000) {
                next->size = 0x4000;
                next->clearMove = 0;
            }
            remain -= 0x4000;
            offset += 0x4000;
            if (remain <= 0) {
                remain = 0;
                next->acquire = 1;
                if (entry->kind == VRAM_KIND_TEXTURE && q->format == TEXTURE_FORMAT_COMPRESSED) {
                    next->acquire = 0;
                }
            }
            if (entry->useExistingAddress == 0) {
                object->uploading = 1;
                object->uploadCount++;
            }
            g->uploadCount++;
            g->nextUpload++;
            if (g->nextUpload >= 256) {
                g->nextUpload = 0;
            }
        }
    }
    if (entry->kind == VRAM_KIND_TEXTURE && q->format == TEXTURE_FORMAT_COMPRESSED) {
        VramUpload *next = &g->uploads[g->nextUpload];

        Fill32(0, next, 0x18);
        *next = *entry;
        next->compressedExtra = 1;
        entry->acquire = 0;
        next->source = q->extra;
        next->size = q->extraBytes;
        next->clearMove = 1;
        next->acquire = 1;
        if (next->useExistingAddress == 0) {
            object->uploading = 1;
            object->uploadCount++;
        }
        g->nextUpload++;
        g->uploadCount++;
        if (g->nextUpload >= 256) {
            g->nextUpload = 0;
        }
    }
    return 1;
}
