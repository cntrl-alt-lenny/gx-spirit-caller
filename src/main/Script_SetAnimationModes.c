#include "game/object_animation.h"
#include "game/script_objects.h"

/* Command 0x5f: mode 0 plays all animations of the model from frame val, 1 and 2 stop them. */
int Script_SetAnimationModes(ScriptModel *model, int mode, u32 flag, u32 val) {
    Object3d *p = model->resources.object;
    unsigned int masked = flag & 1;

    switch (mode) {
    case 0:
        if (model->resources.animations & ANIMATE_NODES) {
            Object3d_SetNodeAnimationMode(p, ANIMATION_SET_FRAME, val, masked);
            Object3d_SetNodeAnimationMode(p, ANIMATION_PLAY, val, masked);
        }
        if (model->resources.animations & ANIMATE_COLOURS) {
            Object3d_SetColourAnimationMode(p, ANIMATION_SET_FRAME, val, masked);
            Object3d_SetColourAnimationMode(p, ANIMATION_PLAY, val, masked);
        }
        if (model->resources.animations & ANIMATE_MATRICES) {
            Object3d_SetMatrixAnimationMode(p, ANIMATION_SET_FRAME, val, masked);
            Object3d_SetMatrixAnimationMode(p, ANIMATION_PLAY, val, masked);
        }
        if (model->resources.animations & ANIMATE_TEXTURES) {
            Object3d_SetTextureFrameMode(p, ANIMATION_SET_FRAME, val, masked);
            Object3d_SetTextureFrameMode(p, ANIMATION_PLAY, val, masked);
        }
        if (model->resources.animations & ANIMATE_VISIBILITY) {
            Object3d_SetVisibilityFrameMode(p, ANIMATION_SET_FRAME, val, masked);
            Object3d_SetVisibilityFrameMode(p, ANIMATION_PLAY, val, masked);
        }
        break;
    case 1:
    case 2:
        if (model->resources.animations & ANIMATE_NODES) {
            Object3d_SetNodeAnimationMode(p, ANIMATION_STOP, val, masked);
        }
        if (model->resources.animations & ANIMATE_COLOURS) {
            Object3d_SetColourAnimationMode(p, ANIMATION_STOP, val, masked);
        }
        if (model->resources.animations & ANIMATE_MATRICES) {
            Object3d_SetMatrixAnimationMode(p, ANIMATION_STOP, val, masked);
        }
        if (model->resources.animations & ANIMATE_TEXTURES) {
            Object3d_SetTextureFrameMode(p, ANIMATION_STOP, val, masked);
        }
        if (model->resources.animations & ANIMATE_VISIBILITY) {
            Object3d_SetVisibilityFrameMode(p, ANIMATION_STOP, val, masked);
        }
        break;
    }
    return 1;
}
