#include "../game/model_globals.h"
#include "../game/library_objects.h"

/* Packs the default polygon attributes. */
void G3d_SetDefaultPolygonAttributes(int lights, int polygonMode, int cull, int polygonId, int alpha,
    int miscFlags) {
    gG3dGlobal.polygonAttr = lights | (polygonMode << 4) | (cull << 6) | miscFlags |
        (polygonId << 24) | (alpha << 16);
}
