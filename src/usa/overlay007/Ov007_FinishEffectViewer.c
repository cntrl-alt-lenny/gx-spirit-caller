#include "../game/ov007_core.h"

int Ov007_FinishEffectViewer(void) {
    Ov007_EndView(&gOv007_View);
    Ov007_EndMenu(&gOv007_Menu);
    func_02021064();
    func_0200ad74();
    func_0202c158();
    func_0202aeec();
    func_02001b84();
    func_020068fc();
    return 1;
}
