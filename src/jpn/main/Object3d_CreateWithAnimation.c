#include "../game/object_animation.h"
#include "../game/object3d.h"
#include <nitro/mi.h>

/* As Object3d_Create, but with texture tracks. Only mode 1 creates an object. */
Object3d *Object3d_CreateWithAnimation(Model *model, TextureTracks *textureTracks, int mode) {
    Object3d *object = Object3d_FindFree();

    if (object == 0) {
        return 0;
    }
    if (model == 0) {
        return 0;
    }
    Fill32(0, object, sizeof(Object3d));
    Copy32(model, object, sizeof(Model));
    if (mode == 1) {
        Object3d *active = Object3d_Activate(object);

        if (active != 0 && textureTracks != 0) {
            active->textureTracks = textureTracks;
            active->textureTracksOn = mode;
        }
        return active;
    }
    return 0;
}
