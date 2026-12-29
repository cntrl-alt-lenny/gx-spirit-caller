/* Only the first buffer is installed. */

#include "../game/model_resources.h"

extern int *gG3dGeBuffer;

void G3d_InstallCommandBuffer(int *p) {
    if (gG3dGeBuffer == 0) {
        *p = 0;
        gG3dGeBuffer = p;
    }
}
