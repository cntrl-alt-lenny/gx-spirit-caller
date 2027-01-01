#include "game/ov004_cursor_moves.h"
#include "game/ov004_setup_geometry.h"
#include "game/ov004_setup_state.h"
#include "game/ov004_strings.h"
#include "ov004_wifi.h"
#include "ov004_setup_tables.h"

typedef struct {
    u16 colours[16];
} Palette;

struct DwcConsoleId;
extern void DWCi_BM_GetWiFiInfo(struct DwcConsoleId *rec);

const UiRect gOv004_OptionsMenuCursorRects[] = {
    { 6, 34, 234, 54 },
    { 6, 78, 234, 98 },
    { 6, 122, 234, 142 },
};

void Ov004_OpenOptionsMenu(void) {
    gOv004_OptionsMenuChosen = 0;
    Ov004_LoadOptionsMenu();
    Ov004_ShowTitle(UI_TITLE_OPTIONS);
    Ov004_ShowTopPicture(UI_PICTURE_OPTIONS);
    Ov004_OpenTopMessage(MSG_OPTIONS_MENU, -1, 0);
    gOv004_OptionsMenuPicture = Ov004_CreateCellEntry(UI_BOTTOM, 0x5b);
    UiOam_SetPosition(gOv004_OptionsMenuPicture, gOv004_OptionsMenuPicturePosition.x,
                      gOv004_OptionsMenuPicturePosition.y);
    gOv004_OptionsMenuPicture->priority = 3;
    Ov004_ShowCursor(gOv004_OptionsMenuCursorRects[gOv004_OptionsMenuChoice].left,
                     gOv004_OptionsMenuCursorRects[gOv004_OptionsMenuChoice].right,
                     gOv004_OptionsMenuCursorRects[gOv004_OptionsMenuChoice].top,
                     gOv004_OptionsMenuCursorRects[gOv004_OptionsMenuChoice].bottom);
    Ov004_SetScreen(Ov004_FadeInOptionsMenu);
}

void Ov004_LoadOptionsMenu(void) {
    UiPath22 palette = gOv004_PathYbBgOptionNcl.path;
    UiPath23 litPalette = gOv004_PathYbBgOption1Ncl.path;
    ConsoleIdentity rec;
    Palette *src;
    Palette *dst;
    int i;
    Palette *palettes;

    Ov004_LoadGraphics(gOv004_PathJbBgOptionNcg, GX_LoadBG2Char);
    Ov004_LoadGraphics(gOv004_PathJb5OptMenuNsc, GX_LoadBG2Scr);
    gOv004_OptionsMenuLitPalettes = Ov004_LoadFile(Ov004_GetLanguagePath(litPalette.name), 0, 4);
    palettes = Ov004_LoadFile(Ov004_GetLanguagePath(palette.name), 0, 4);
    DWCi_BM_GetWiFiInfo(&rec);
    if (rec.userId == 0) {
        src = &palettes[6];
        dst = &palettes[2];
        for (i = 0; i < 2; i++) {
            MI_CpuCopyBytes(src, dst, sizeof(Palette));
            src++;
            dst++;
        }
    }
    DC_FlushRange(palettes, 0x200);
    GX_LoadBGPltt(palettes, 0, 0x200);
    Ov004_FreeFile(palettes);

    SET_BG_PRIORITY(REG_DB_BG0CNT, 3);
    SET_BG_PRIORITY(REG_DB_BG1CNT, 3);
    SET_BG_PRIORITY(REG_BG1CNT, 3);
    SET_BG_PRIORITY(REG_BG2CNT, 3);
}

void Ov004_FadeInOptionsMenu(void) {
    Ov004_StartFade(UI_FADE_FROM_WHITE, UI_TOP, UI_BG0, 8);
    Ov004_StartFade(UI_FADE_FROM_WHITE, UI_BOTTOM, UI_BG2 | UI_OBJ, 8);
    Ov004_ShowLayers(UI_TOP, UI_BG0);
    Ov004_ShowLayers(UI_BOTTOM, UI_BG2 | UI_OBJ);
    Ov004_SetScreen(Ov004_WaitForOptionsMenuFade);
}

void Ov004_WaitForOptionsMenuFade(void) {
    if (Ov004_IsFadeOrDelayRunning(UI_TOP)) {
        return;
    }
    if (Ov004_IsFadeOrDelayRunning(UI_BOTTOM)) {
        return;
    }
    Ov004_EnterButtonBar(UI_BAR_BACK_OK);
    Ov004_SetScreen(Ov004_WaitForOptionsMenuBar);
}

void Ov004_WaitForOptionsMenuBar(void) {
    if (Ov004_GetBarResult() == UI_BAR_SLIDING) {
        return;
    }
    Ov004_UnlockButtonBar();
    Ov004_SetScreen(Ov004_RunOptionsMenu);
}

void Ov004_RunOptionsMenu(void) {
    Ov004_ReadOptionsMenuInput();
    Ov004_UpdateOptionsMenu();
    Ov004_HandleOptionsMenuAnswer();
}

void Ov004_ReadOptionsMenuInput(void) {
    int i;

    for (i = 0; i < 3U; i++) {
        if (Ov004_IsRectTouched(&gOv004_OptionsMenuButtons[i])) {
            Ov004_AnswerButtonBar(UI_BAR_RIGHT);
            gOv004_OptionsMenuChoice = i;
            Ov004_ShowCursor(gOv004_OptionsMenuCursorRects[gOv004_OptionsMenuChoice].left,
                             gOv004_OptionsMenuCursorRects[gOv004_OptionsMenuChoice].right,
                             gOv004_OptionsMenuCursorRects[gOv004_OptionsMenuChoice].top,
                             gOv004_OptionsMenuCursorRects[gOv004_OptionsMenuChoice].bottom);
            return;
        }
    }
    if (Ov004_IsKeyPressed(UI_KEY_A)) {
        Ov004_AnswerButtonBar(UI_BAR_RIGHT);
    } else if (Ov004_IsKeyPressed(UI_KEY_B)) {
        Ov004_AnswerButtonBar(UI_BAR_LEFT);
    } else if (Ov004_IsKeyRepeated(UI_KEY_UP)) {
        Ov004_MoveOptionsMenuCursor(UI_MOVE_UP);
    } else if (Ov004_IsKeyRepeated(UI_KEY_DOWN)) {
        Ov004_MoveOptionsMenuCursor(UI_MOVE_DOWN);
    }
}

void Ov004_UpdateOptionsMenu(void) {
}

void Ov004_HandleOptionsMenuAnswer(void) {
    ConsoleIdentity rec;

    switch (Ov004_GetBarResult()) {
    case UI_BAR_LEFT:
        Ov004_PlaySound(UI_SOUND_BACK);
        break;
    case UI_BAR_RIGHT:
        DWCi_BM_GetWiFiInfo(&rec);
        if (gOv004_OptionsMenuChoice != 0 && rec.userId == 0) {
            Ov004_PlaySound(UI_SOUND_REFUSED);
            Ov004_SetBarResult(UI_BAR_NONE);
            return;
        }
        Ov004_PlaySound(UI_SOUND_DECIDE);
        Ov004_LightOptionsMenuChoice();
        gOv004_OptionsMenuChosen = 1;
        break;
    default:
        return;
    }
    Ov004_SetScreen(Ov004_CloseOptionsMenu);
}

void Ov004_CloseOptionsMenu(void) {
    Ov004_LockButtonBar();
    Ov004_StartDelay(8);
    Ov004_SetScreen(Ov004_FadeOutOptionsMenu);
}

void Ov004_FadeOutOptionsMenu(void) {
    if (Ov004_IsFadeOrDelayRunning(UI_TOP)) {
        return;
    }
    if (gOv004_OptionsMenuChosen != 0) {
        Ov004_CloseButtonBar();
    }
    Ov004_StartFade(UI_FADE_TO_WHITE, UI_TOP, UI_BG0, 8);
    Ov004_StartFade(UI_FADE_TO_WHITE, UI_BOTTOM, UI_BG2 | UI_OBJ, 8);
    Ov004_SetScreen(Ov004_LeaveOptionsMenu);
}

void Ov004_LeaveOptionsMenu(void) {
    if (Ov004_IsFadeOrDelayRunning(UI_TOP)) {
        return;
    }
    if (Ov004_IsFadeOrDelayRunning(UI_BOTTOM)) {
        return;
    }
    if (Ov004_IsButtonBarNotClosing() == 0) {
        return;
    }

    Ov004_FreeOamEntry(gOv004_OptionsMenuPicture);
    Ov004_HideCursor();
    Ov004_CloseTopMessage();
    Ov004_FreeFile(gOv004_OptionsMenuLitPalettes);
    Ov004_HideLayers(UI_TOP, UI_BG0);
    Ov004_HideLayers(UI_BOTTOM, UI_BG2 | UI_OBJ);

    if (gOv004_OptionsMenuChosen == 0) {
        Ov004_SetScreenEntry(UI_STEPS_KEEP, UI_BAR_KEEP);
        Ov004_SetScreen(Ov004_OpenTopMenu);
        return;
    }
    switch (gOv004_OptionsMenuChoice) {
    case 0:
        Ov004_SetScreenEntry(UI_STEPS_KEEP, UI_BAR_OPEN);
        Ov004_SetScreen(Ov004_OpenSystemInfo);
        break;
    case 1:
        Ov004_SetScreenEntry(UI_STEPS_KEEP, UI_BAR_OPEN);
        Ov004_SetScreen(Ov004_OpenEraseQuestion);
        break;
    case 2:
        Ov004_SetScreenEntry(UI_STEPS_KEEP, UI_BAR_OPEN);
        Ov004_SetScreen(Ov004_OpenMoveWarning);
        break;
    }
}

void Ov004_MoveOptionsMenuCursor(int dir) {
    if (dir == UI_MOVE_UP) {
        gOv004_OptionsMenuChoice = FX_ModS32(gOv004_OptionsMenuChoice + 2, 3);
    } else {
        gOv004_OptionsMenuChoice = FX_ModS32(gOv004_OptionsMenuChoice + 1, 3);
    }
    Ov004_PlaySound(UI_SOUND_CURSOR);
    Ov004_ShowCursor(gOv004_OptionsMenuCursorRects[gOv004_OptionsMenuChoice].left,
                     gOv004_OptionsMenuCursorRects[gOv004_OptionsMenuChoice].right,
                     gOv004_OptionsMenuCursorRects[gOv004_OptionsMenuChoice].top,
                     gOv004_OptionsMenuCursorRects[gOv004_OptionsMenuChoice].bottom);
}
