#include "game/ov019_core.h"

/* Second step, once a frame: both screens and their sprites. */
int Ov019_UpdateDuelistList(void) {
    int listDone = Ov019_UpdateList(&gOv019_List);
    int infoDone = Ov019_UpdateInfo(&gOv019_Info);

    Ov019_AddListSprites(&gOv019_List);
    Ov019_AddPortraitSprites(&gOv019_Info);
    func_02005e20(ENGINE_MAIN);
    func_02005e20(ENGINE_SUB);
    func_02005ca0(ENGINE_MAIN);
    func_02005ca0(ENGINE_SUB);
    return listDone & infoDone;
}
