#include "../game/library_objects.h"

extern G3dGlobal gG3dGlobal;

/* Packs the default polygon attributes. */
void SetPackedField9C(int lights, int polygonMode, int cull, int polygonId, int alpha,
    int miscFlags) {
    gG3dGlobal.polygonAttr = lights | (polygonMode << 4) | (cull << 6) | miscFlags |
        (polygonId << 24) | (alpha << 16);
}
