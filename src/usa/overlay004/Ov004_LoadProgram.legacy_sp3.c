#include "ov004_wifi.h"

extern const char *const gOv004_MessagePaths[];
extern const char gOv004_PathUsaBmg[];
extern const char gOv004_PathJtMainNce[];
extern const char gOv004_PathJbMainNce[];
extern const char gOv004_PathJtBgMainNcg[];
extern const char gOv004_PathJtBgMainNcl[];
extern const char gOv004_PathJtObjMainNcg[];
extern const char gOv004_PathXtObjMainNcl[];
extern const char gOv004_PathJbBgStep1Ncg[];
extern const char gOv004_PathJbBgStep1Ncl[];
extern const char gOv004_PathJbObjMainNcg[];
extern const char gOv004_PathYbObjMainNcl[];
extern const char gOv004_PathJtTopNsc[];
extern const char gOv004_PathJtStep1Nsc[];

void Ov004_LoadProgram(void) {
    Ov004_LoadSettings();
    Ov004_InitMessageFiles();
    Ov004_InitCursor();
    Ov004_InitTitle();
    Ov004_ResetTopMessage();

    if (Ov004_GetLanguage() == LANGUAGE_ENGLISH && Ov004_HasOption(OPTION_USA)) {
        gOv004_Messages = Ov004_LoadMessages(gOv004_PathUsaBmg);
    } else {
        gOv004_Messages = Ov004_LoadMessages(gOv004_MessagePaths[Ov004_GetLanguage()]);
    }

    Ov004_LoadCells(UI_TOP, Ov004_GetLanguagePath(gOv004_PathJtMainNce));
    Ov004_LoadCells(UI_BOTTOM, Ov004_GetLanguagePath(gOv004_PathJbMainNce));
    Ov004_LoadGraphics(gOv004_PathJtBgMainNcg, GXS_LoadBG1Char);
    Ov004_LoadGraphics(gOv004_PathJtBgMainNcl, GXS_LoadBGPltt);
    Ov004_LoadGraphics(gOv004_PathJtObjMainNcg, GXS_LoadOBJ);
    Ov004_LoadGraphics(gOv004_PathXtObjMainNcl, GXS_LoadOBJPltt);
    Ov004_LoadGraphics(gOv004_PathJbBgStep1Ncg, GX_LoadBG2Char);
    Ov004_LoadGraphics(gOv004_PathJbBgStep1Ncl, GX_LoadBGPltt);
    Ov004_LoadGraphics(gOv004_PathJbObjMainNcg, GX_LoadOBJ);
    Ov004_LoadGraphics(gOv004_PathYbObjMainNcl, GX_LoadOBJPltt);
    switch (Ov004_GetStartMode()) {
    case START_MENU:
        Ov004_LoadGraphics(gOv004_PathJtTopNsc, GXS_LoadBG1Scr);
        break;
    case START_CONNECTIONS:
        Ov004_LoadGraphics(gOv004_PathJtStep1Nsc, GXS_LoadBG1Scr);
        break;
    }

    SET_BG_PRIORITY(REG_DB_BG1CNT, 3);
    SET_BG_PRIORITY(REG_BG1CNT, 3);
    SET_BG_PRIORITY(REG_BG1CNT, 3);
    Ov004_ShowLayers(UI_TOP, UI_BG1);
    Ov004_ShowLayers(UI_BOTTOM, UI_BG1);
    Ov004_SetScreen(Ov004_FadeInProgram);
}
