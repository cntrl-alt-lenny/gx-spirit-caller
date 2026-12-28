/* Drop the fourth column of the projection matrix before copying it to both transforms. */
#include "../game/object3d.h"

extern void G3i_OrthoW_(int top, int bottom, int nearz, int farz, int left, int right, int scale,
        int load, int *out);

int Object3d_SetOrthographicView(Object3dView *view) {
    int projection[16];

    if (view->prepare != 0) {
        view->prepare(view);
    }
    G3i_OrthoW_(-0x70000, 0x70000, -0x80000, 0x80000, -0x400000, 0x400000, 0x400000, 1, projection);
    view->position.m[0] = projection[0];
    view->position.m[1] = projection[1];
    view->position.m[2] = projection[2];
    view->position.m[3] = projection[4];
    view->position.m[4] = projection[5];
    view->position.m[5] = projection[6];
    view->position.m[6] = projection[8];
    view->position.m[7] = projection[9];
    view->position.m[8] = projection[10];
    view->position.m[9] = projection[12];
    view->position.m[10] = projection[13];
    view->position.m[11] = projection[14];
    Object3d_CopyMatrix(&view->position, &view->direction);
    return 1;
}
