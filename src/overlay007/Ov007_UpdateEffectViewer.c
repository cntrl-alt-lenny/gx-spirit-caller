#include "game/hw_registers.h"
#include "game/ov007_core.h"

int Ov007_UpdateEffectViewer(void) {
    int isMenuDone = Ov007_UpdateMenu(&gOv007_Menu);
    int isViewDone = Ov007_UpdateView(&gOv007_View);

    ScriptPlayer_Update();
    Object3d_Update();
    Ov007_DrawMenu(&gOv007_Menu);
    Ov007_DrawView(&gOv007_View);
    ScriptPlayer_Draw();
    Object3d_Draw();
    /* The 3D picture is complete. */
    REG_SWAP_BUFFERS = (gDepthBufferW << 1) | gManualSort;
    return (isMenuDone != 0 && isViewDone != 0) ? 1 : 0;
}
