#include "../game/script_views.h"
#include "../game/script_state.h"

#include "../game/object3d.h"

int Script_SetBillboardMatrix(const Matrix43 *src) {
    *(Matrix43 *)gScriptShared.billboardMatrix = *src;
    return 1;
}
