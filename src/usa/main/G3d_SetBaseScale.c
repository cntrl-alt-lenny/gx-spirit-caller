#include <nitro/vec.h>

#include "../game/library_objects.h"

extern Vec3 gG3dGlobal_BaseScale;
extern G3dGlobal gG3dGlobal;

void G3d_SetBaseScale(const Vec3 *src) {
    gG3dGlobal_BaseScale = *src;
    gG3dGlobal.flags &= ~0xa4u;
}
