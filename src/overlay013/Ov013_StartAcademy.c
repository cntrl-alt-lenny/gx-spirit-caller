#include "game/ov013_core.h"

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
    func_ov000_021ab4bc(1, PLANE_BG1);
    func_ov000_021acebc();
    func_ov000_021ace84(1);
    func_ov000_021aed18(1);
    func_ov000_021af3d0(1);
    func_ov000_021ad3e8();
    func_ov000_021adc30(9);
    func_ov000_021adb70();
    func_ov000_021af338(12);
    func_ov000_021af368(0x120);
    func_ov000_021ace2c(1);
    REG_BG2CNT &= ~BGCNT_PRIORITY;
    REG_BG3CNT = (REG_BG3CNT & ~BGCNT_PRIORITY) | 1;
    if (data_021040ac.result == 0) {
        Ov013_OpenPlaceMenu(work->page);
        func_ov000_021add44(func_0202c0c0(TEXT_THIS_IS_THE_CAMPUS), 0);
    }
    func_020018d4(0xc0);
    func_ov000_021b1200();
    func_02005800(Ov013_OnVBlank);
    GX_DispOn();
    REG_DB_DISPCNT |= DISPLAY_ON;
    func_ov000_021b282c(2);
    if (func_ov000_021b142c()) {
        if (SYSTEM_WORK()->keepMusic) {
            SYSTEM_WORK()->keepMusic = 0;
        } else {
            func_ov000_021b284c();
        }
    }
    func_0201c198(3);
    return 1;
}
