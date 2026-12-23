#include "game/ov009_core.h"

extern void func_0200ad90(void);        /* frees the 3D objects */
extern int func_02000ef8(void);         /* goes back to the scene before, if there is one */
extern void func_020071a4(int overlay, int secondOverlay, int scene);   /* the next scene */
extern int Ov021_RunCreditsScene(void);

/* Third step: frees everything and leaves, to the credits if their password was typed. */
int Ov009_FinishPassword(void) {
    Ov009_EndKeypad(&gOv009_Keypad);
    Ov009_EndDisplay(&gOv009_Display);
    func_020210b8();
    func_0200ad90();
    func_0202c1ac();
    func_0202af40();
    func_02001ba4();
    func_02006918();
    GXx_SetMasterBrightness_(REG_MASTER_BRIGHT, -16);
    GXx_SetMasterBrightness_(REG_DB_MASTER_BRIGHT, -16);
    if (data_021040ac.creditsByPassword != 0) {
        func_020071a4(21, -1, (int)Ov021_RunCreditsScene);
        return 0;
    }
    return func_02000ef8() == 0;
}
