#include "game/hw_registers.h"
#include "game/object_model.h"
#include "game/ov006_core.h"
#include "game/ov021_core.h"

int Ov021_DrawScripts(void) {
    ScriptPlayer_Draw();
    if (gOv021_Credits.use3d != 0) {
        Object3d_Draw();
        REG_SWAP_BUFFERS = (gDepthBufferW << 1) | gManualSort;
    }
    return 1;
}
