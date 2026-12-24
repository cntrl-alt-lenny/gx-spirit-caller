#include "../game/ov007_core.h"

int Ov007_UpdateEffectViewer(void) {
    int isMenuDone = Ov007_UpdateMenu(&gOv007_Menu);
    int isViewDone = Ov007_UpdateView(&gOv007_View);

    func_020210c8();
    func_0200dda8();
    Ov007_DrawMenu(&gOv007_Menu);
    Ov007_DrawView(&gOv007_View);
    func_02021104();
    func_0200e9a8();
    /* SWAP_BUFFERS: the 3D picture is complete. */
    *(int *)0x04000540 = (data_020c3d68 << 1) | data_02103cc0;
    return (isMenuDone != 0 && isViewDone != 0) ? 1 : 0;
}
