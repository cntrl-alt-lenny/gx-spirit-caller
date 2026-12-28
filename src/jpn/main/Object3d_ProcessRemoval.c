#include <nitro/mi.h>

typedef struct {
    unsigned int _pad_low : 21;
    unsigned int count : 4;
    unsigned int _pad_high : 7;
} Bits60;

typedef struct Object3d {
    char _pad_00[0x58];
    void (*callback)(void *);
    void *argument;
    Bits60 flags;
    char _pad_64[0x284 - 0x64];
} Object3d;

extern int Object3d_ReleaseTextures(Object3d *arg);
extern int TextureVram_CancelObjectUploads(struct Object3d *key);

void Object3d_ProcessRemoval(Object3d *object) {
    object->flags.count += 1;
    if (object->flags.count <= 2) {
        return;
    }

    Object3d_ReleaseTextures(object);
    TextureVram_CancelObjectUploads(object);

    if (object->callback) {
        object->callback(object->argument);
    }

    Fill32(0, object, 0x284);
}
