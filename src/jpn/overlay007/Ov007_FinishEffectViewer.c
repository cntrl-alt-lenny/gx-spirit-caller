#include "../game/ov007_core.h"

int Ov007_FinishEffectViewer(void) {
    Ov007_EndView(&gOv007_View);
    Ov007_EndMenu(&gOv007_Menu);
    ScriptPlayer_Finish();
    Object3d_Finish();
    GameText_Free();
    CardData_Free();
    Text_FreeFonts();
    Memory_FreeGroups();
    return 1;
}
