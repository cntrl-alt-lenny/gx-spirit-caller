#include "game/ov007_core.h"

int Ov007_UpdateEffectViewer(void) {
    int isMenuDone = Ov007_UpdateMenu(&gOv007_Menu);
    int isViewDone = Ov007_UpdateView(&gOv007_View);

    func_0202111c();
    func_0200ddc4();
    Ov007_DrawMenu(&gOv007_Menu);
    Ov007_DrawView(&gOv007_View);
    func_02021158();
    func_0200e9c4();
    /* SWAP_BUFFERS: the 3D picture is complete. */
    *(int *)0x04000540 = (data_020c3e48 << 1) | data_02103da0;
    return (isMenuDone != 0 && isViewDone != 0) ? 1 : 0;
}
