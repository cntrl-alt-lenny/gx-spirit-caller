#include "../game/ov009_core.h"

extern void func_0200ad74(void);        /* frees the 3D objects */
extern int func_02000ef8(void);         /* goes back to the scene before, if there is one */
extern void func_02007188(int overlay, int secondOverlay, int scene);   /* the next scene */
extern int Ov021_RunCreditsScene(void);

/* Third step: frees everything and leaves, to the credits if their password was typed. */
int Ov009_FinishPassword(void) {
    Ov009_EndKeypad(&gOv009_Keypad);
    Ov009_EndDisplay(&gOv009_Display);
    func_02021064();
    func_0200ad74();
    func_0202c158();
    func_0202aeec();
    func_02001b84();
    func_020068fc();
    GXx_SetMasterBrightness_(REG_MASTER_BRIGHT, -16);
    GXx_SetMasterBrightness_(REG_DB_MASTER_BRIGHT, -16);
    if (data_02103fcc.creditsByPassword != 0) {
        func_02007188(21, -1, (int)Ov021_RunCreditsScene);
        return 0;
    }
    return func_02000ef8() == 0;
}
