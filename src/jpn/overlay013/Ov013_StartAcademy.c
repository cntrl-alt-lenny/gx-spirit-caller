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
    Ov000_ShowPlanes(1, PLANE_BG1);
    Ov000_InitWindow();
    Ov000_HideTimeBar(1);
    Ov000_ShowFinger(1);
    Ov000_SetWindowFlag13(1);
    Ov000_OpenWindow();
    Ov000_SetNameColour(9);
    Ov000_RunWindowFree();
    Ov000_SetMenuPlanes(12);
    Ov000_SetMenuTiles(0x120);
    Ov000_SetCursorSounds(1);
    REG_BG2CNT &= ~BGCNT_PRIORITY;
    REG_BG3CNT = (REG_BG3CNT & ~BGCNT_PRIORITY) | 1;
    if (gSharedState.result == 0) {
        Ov013_OpenPlaceMenu(work->page);
        Ov000_DrawText(GameText_Get(TEXT_THIS_IS_THE_CAMPUS), 0);
    }
    Text_LoadFonts(0xc0);
    Ov000_InitScripts();
    VBlank_SetCallback(Ov013_OnVBlank);
    GX_DispOn();
    REG_DB_DISPCNT |= DISPLAY_ON;
    Ov000_SetPlace(2);
    if (Ov000_IsScriptDone()) {
        if (SYSTEM_WORK()->keepMusic) {
            SYSTEM_WORK()->keepMusic = 0;
        } else {
            Ov000_PlayPlaceMusic();
        }
    }
    StoryEvent_SetTrigger(3);
    return 1;
}
