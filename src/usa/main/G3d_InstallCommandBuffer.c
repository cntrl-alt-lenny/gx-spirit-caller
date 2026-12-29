/* Only the first buffer is installed. */

#include "../game/geometry_state.h"
#include "../game/model_resources.h"

void G3d_InstallCommandBuffer(int *p) {
    if (gG3dGeBuffer == 0) {
        *p = 0;
        gG3dGeBuffer = (GeometryBuffer *)p;
    }
}
