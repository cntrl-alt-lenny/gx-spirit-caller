#include "../game/ov019_core.h"

/* Second step, once a frame: both screens and their sprites. */
int Ov019_UpdateDuelistList(void) {
    int listDone = Ov019_UpdateList(&gOv019_List);
    int infoDone = Ov019_UpdateInfo(&gOv019_Info);

    Ov019_AddListSprites(&gOv019_List);
    Ov019_AddPortraitSprites(&gOv019_Info);
    SpriteList_Send(ENGINE_MAIN);
    SpriteList_Send(ENGINE_SUB);
    SpriteList_Clear(ENGINE_MAIN);
    SpriteList_Clear(ENGINE_SUB);
    return listDone & infoDone;
}
