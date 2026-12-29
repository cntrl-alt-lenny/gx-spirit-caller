#include "../game/script_views.h"
#include "../game/script_state.h"

#include "../game/object3d.h"

int Script_GetBillboardMatrix(Matrix43 *dst) {
    *dst = *(Matrix43 *)gScriptShared.billboardMatrix;
    return 1;
}
