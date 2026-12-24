#include "../game/ov009_core.h"

extern void Object3d_Finish(void);        /* frees the 3D objects */
extern int Scene_ReturnToPrevious(void);         /* goes back to the scene before, if there is one */
extern void Overlay_Request(int overlay, int secondOverlay, int scene);   /* the next scene */
extern int Ov021_RunCreditsScene(void);

/* Third step: frees everything and leaves, to the credits if their password was typed. */
int Ov009_FinishPassword(void) {
    Ov009_EndKeypad(&gOv009_Keypad);
    Ov009_EndDisplay(&gOv009_Display);
    ScriptPlayer_Finish();
    Object3d_Finish();
    GameText_Free();
    CardData_Free();
    Text_FreeFonts();
    Memory_FreeGroups();
    GXx_SetMasterBrightness_(REG_MASTER_BRIGHT, -16);
    GXx_SetMasterBrightness_(REG_DB_MASTER_BRIGHT, -16);
    if (gSharedState.creditsByPassword != 0) {
        Overlay_Request(21, -1, (int)Ov021_RunCreditsScene);
        return 0;
    }
    return Scene_ReturnToPrevious() == 0;
}
