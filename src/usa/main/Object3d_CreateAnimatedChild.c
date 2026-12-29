#include "../game/object_animation.h"
#include "../game/object3d.h"

/* As Object3d_CreateChild, and with mode 1 also with texture tracks. */
Object3d *Object3d_CreateAnimatedChild(Model *model, Object3d *parent,
    TextureTracks *textureTracks, int mode) {
    Object3d *object = Object3d_CreateChild(model, parent);
    Object3d *active;

    if (object == 0) {
        return 0;
    }
    if (mode != 1) {
        return object;
    }
    active = Object3d_Activate(object);
    if (active != 0 && textureTracks != 0) {
        active->textureTracks = textureTracks;
        active->textureTracksOn = mode;
    }
    return active;
}
