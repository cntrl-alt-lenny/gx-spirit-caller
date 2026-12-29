#include "../game/object3d.h"

int TextureVram_CancelObjectUploads(struct Object3d *key) {
    TextureVram *state = &gTextureVram;
    u16 i = state->firstUpload;

    if (i != state->nextUpload) {
        do {
            VramUpload *upload = &state->uploads[i];
            if (upload->object == key) {
                upload->object = 0;
            }
            i++;
            if (i >= 0x100) {
                i = 0;
            }
        } while (i != state->nextUpload);
    }
    return 1;
}
