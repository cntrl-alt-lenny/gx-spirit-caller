#include "ov004_wifi.h"

extern const char gOv004_PathJbBgHlNcg[];

void Ov004_InitTitle(void) {
    gOv004_Title = Ov004_AllocMemory(TITLE_SIZE, 4);
    Ov004_LoadGraphics(gOv004_PathJbBgHlNcg, GX_LoadBG1Char);

    switch (Ov004_GetStartMode()) {
    case START_MENU:
        Ov004_LoadGraphics(gOv004_TitlePaths[UI_TITLE_WIFI], GX_LoadBG1Scr);
        break;
    case START_CONNECTIONS:
        Ov004_LoadGraphics(gOv004_TitlePaths[UI_TITLE_CONNECTION], GX_LoadBG1Scr);
        break;
    }
}
