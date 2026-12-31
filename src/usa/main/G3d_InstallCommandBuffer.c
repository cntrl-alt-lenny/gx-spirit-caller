/* Only the first buffer is installed. */

#include "../game/geometry_state.h"

void G3d_InstallCommandBuffer(GeometryBuffer *buffer) {
    if (gG3dGeBuffer == 0) {
        buffer->count = 0;
        gG3dGeBuffer = buffer;
    }
}
