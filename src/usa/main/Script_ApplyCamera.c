#include <nitro/vec.h>

#include "../game/script_objects.h"

extern void G3i_LookAt_(Vec3 *eye, Vec3 *up, Vec3 *target, int load, int *out);
extern void Matrix_TransposeBasis(int *in, int *out);
extern int Script_SetBillboardMatrix(const Matrix43 *src);
extern void G3i_PerspectiveW_(int a, int b, int aspect, int nearz, int farz, int scale, int load,
        int *out);

int Script_ApplyCamera(ScriptCamera *camera) {
    Matrix43 matrix, billboard;
    Vec3 eye, target;
    Object3dView *view;

    if (!camera->active) {
        return 1;
    }
    camera->eye.x <<= 4;
    camera->eye.y <<= 4;
    camera->eye.z <<= 4;
    camera->target.x <<= 4;
    camera->target.y <<= 4;
    camera->target.z <<= 4;
    camera->shake.x <<= 4;
    camera->shake.y <<= 4;
    camera->shake.z <<= 4;
    eye.x = camera->eye.x + camera->shake.x;
    eye.y = camera->eye.y + camera->shake.y;
    eye.z = camera->eye.z + camera->shake.z;
    target.x = camera->target.x + camera->shake.x;
    target.y = camera->target.y + camera->shake.y;
    target.z = camera->target.z + camera->shake.z;
    G3i_LookAt_(&eye, (Vec3 *)&camera->up, &target, 1, matrix.m);
    view = Object3d_GetView(VIEW_CAMERA);
    view->position = matrix;
    view->direction = matrix;
    *(Vec3 *)&view->eyeX = eye;
    *(Vec3 *)&view->targetX = target;
    *(ScriptVec *)&view->upX = camera->up;
    view->unkA0 = 30.0f;
    Object3d_GetView(VIEW_FLAT);
    billboard = matrix;
    billboard.m[9] = 0;
    billboard.m[10] = 0;
    billboard.m[11] = 0;
    Matrix_TransposeBasis(billboard.m, billboard.m);
    Script_SetBillboardMatrix(&billboard);
    gScriptCameraMatrix = billboard;
    REG_MTX_MODE = 0;
    REG_MTX_IDENTITY = 0;
    G3i_PerspectiveW_(0x800, 0xddb, 0x1555, 0x100, 0x800000, 0x1000, 1, 0);
    REG_MTX_MODE = MTX_MODE_TEXTURE;
    REG_MTX_IDENTITY = 0;
    camera->eye.x >>= 4;
    camera->eye.y >>= 4;
    camera->eye.z >>= 4;
    camera->target.x >>= 4;
    camera->target.y >>= 4;
    camera->target.z >>= 4;
    camera->shake.x >>= 4;
    camera->shake.y >>= 4;
    camera->shake.z >>= 4;
    return 1;
}
