#include "../game/ov013_core.h"

/* Second step: layers, backgrounds, the window of overlay 0 and the music. Opens the menu, unless
 * the player comes back to a place. */
int Ov013_StartAcademy(void) {
    AcademyWork *work = &gOv013_Work;

    REG_BG1CNT = (REG_BG1CNT & BGCNT_KEEP) | BG_SLOT_PLUS_2 | BG_256_COLOURS | 0x10 | BG_MAP(30);
    REG_DB_BG1CNT = (REG_DB_BG1CNT & BGCNT_KEEP) | BG_SLOT_PLUS_2 | BG_256_COLOURS | BG_TILES(1)
        | BG_MAP(4);
    REG_BG0CNT = (REG_BG0CNT & ~BGCNT_PRIORITY) | 2;
    REG_BG1CNT = (REG_BG1CNT & ~BGCNT_PRIORITY) | 3;
    REG_DB_BG1CNT = (REG_DB_BG1CNT & ~BGCNT_PRIORITY) | 3;
    Ov013_LoadBackgrounds(0);
    func_ov000_021ab3dc(1, PLANE_BG1);
    func_ov000_021acddc();
    func_ov000_021acda4(1);
    func_ov000_021aec2c(1);
    func_ov000_021af2e4(1);
    func_ov000_021ad308();
    func_ov000_021adb50(9);
    func_ov000_021ada90();
    func_ov000_021af24c(12);
    func_ov000_021af27c(0x120);
    func_ov000_021acd4c(1);
    REG_BG2CNT &= ~BGCNT_PRIORITY;
    REG_BG3CNT = (REG_BG3CNT & ~BGCNT_PRIORITY) | 1;
    if (data_02103fcc.result == 0) {
        Ov013_OpenPlaceMenu(work->page);
        func_ov000_021adc64(func_0202c06c(TEXT_THIS_IS_THE_CAMPUS), 0);
    }
    func_020018b4(0xc0);
    func_ov000_021b1114();
    func_020057e4(Ov013_OnVBlank);
    GX_DispOn();
    REG_DB_DISPCNT |= DISPLAY_ON;
    func_ov000_021b2740(2);
    if (func_ov000_021b1340()) {
        if (SYSTEM_WORK()->keepMusic) {
            SYSTEM_WORK()->keepMusic = 0;
        } else {
            func_ov000_021b2760();
        }
    }
    func_0201c144(3);
    return 1;
}
