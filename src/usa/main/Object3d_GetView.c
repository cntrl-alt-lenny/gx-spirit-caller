/* The draw loop selects one of two cameras. */
#include "../game/object3d.h"

Object3dView *Object3d_GetView(int index) {
    if (index < 0 || index >= VIEW_COUNT) {
        return 0;
    }
    return &gObject3dViews[index];
}
