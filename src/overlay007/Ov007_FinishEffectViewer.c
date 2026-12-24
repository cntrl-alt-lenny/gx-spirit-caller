#include "game/ov007_core.h"

int Ov007_FinishEffectViewer(void) {
    Ov007_EndView(&gOv007_View);
    Ov007_EndMenu(&gOv007_Menu);
    func_020210b8();
    func_0200ad90();
    func_0202c1ac();
    func_0202af40();
    func_02001ba4();
    func_02006918();
    return 1;
}
