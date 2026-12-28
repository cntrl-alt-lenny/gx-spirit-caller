#include "../game/script_objects.h"

typedef struct Obj Obj;
extern int Object3d_SetNodeAnimationMode(struct Object3d *object, int mode, unsigned int val,
        int flag);
extern int Object3d_SetMatrixAnimationMode(struct Object3d *object, unsigned int mode,
        unsigned int val, int flag);
extern int Object3d_SetColourAnimationMode(Obj *o, unsigned int mode, int val, int flag);
extern int Object3d_SetTextureFrameMode(Obj *o, unsigned int mode, int val, int flag);
extern int Object3d_SetVisibilityFrameMode(Obj *o, unsigned int mode, int val, int flag);

int Script_SetAnimationModes(ScriptModel *model, int mode, u32 flag, u32 val) {
    void *p = model->resources.object;
    unsigned int masked = flag & 1;

    switch (mode) {
    case 0:
        if (model->resources.animations & 1) {
            Object3d_SetNodeAnimationMode(p, 6, val, masked);
            Object3d_SetNodeAnimationMode(p, 1, val, masked);
        }
        if (model->resources.animations & 2) {
            Object3d_SetColourAnimationMode(p, 6, val, masked);
            Object3d_SetColourAnimationMode(p, 1, val, masked);
        }
        if (model->resources.animations & 4) {
            Object3d_SetMatrixAnimationMode(p, 6, val, masked);
            Object3d_SetMatrixAnimationMode(p, 1, val, masked);
        }
        if (model->resources.animations & 8) {
            Object3d_SetTextureFrameMode(p, 6, val, masked);
            Object3d_SetTextureFrameMode(p, 1, val, masked);
        }
        if (model->resources.animations & 16) {
            Object3d_SetVisibilityFrameMode(p, 6, val, masked);
            Object3d_SetVisibilityFrameMode(p, 1, val, masked);
        }
        break;
    case 1:
    case 2:
        if (model->resources.animations & 1) {
            Object3d_SetNodeAnimationMode(p, 5, val, masked);
        }
        if (model->resources.animations & 2) {
            Object3d_SetColourAnimationMode(p, 5, val, masked);
        }
        if (model->resources.animations & 4) {
            Object3d_SetMatrixAnimationMode(p, 5, val, masked);
        }
        if (model->resources.animations & 8) {
            Object3d_SetTextureFrameMode(p, 5, val, masked);
        }
        if (model->resources.animations & 16) {
            Object3d_SetVisibilityFrameMode(p, 5, val, masked);
        }
        break;
    }
    return 1;
}
