#include "ov004_wifi.h"
#include "ov004_setup_tables.h"

extern u8 gOv004_TopMenuChoice;
extern void *gOv004_TopMenuLitPalettes;
extern const UiRect gOv004_TopMenuButtons[2];
extern char gOv004_PathJbBgStep1Ncg2[];
extern char gOv004_PathJbBgStep1Ncl2[];
extern char gOv004_PathJb2MenuNsc[];

const UiRect gOv004_TopMenuCursorRects[] = {
    { 6, 30, 158, 146 },
    { 178, 30, 234, 146 },
};

void Ov004_OpenTopMenu(void) {
    Ov004_LoadTopMenu();
    Ov004_ShowTitle(UI_TITLE_WIFI);
    Ov004_OpenTopMessage(MSG_TOP_MENU, -1, 0);
    Ov004_ShowTopPicture(4);
    Ov004_ShowCursor(gOv004_TopMenuCursorRects[gOv004_TopMenuChoice].left,
                     gOv004_TopMenuCursorRects[gOv004_TopMenuChoice].right,
                     gOv004_TopMenuCursorRects[gOv004_TopMenuChoice].top,
                     gOv004_TopMenuCursorRects[gOv004_TopMenuChoice].bottom);
    Ov004_SetScreen(Ov004_FadeInTopMenu);
}

void Ov004_LoadTopMenu(void) {
    UiPath22 path = gOv004_PathYbBgStep11Ncl.path;

    Ov004_LoadGraphics(gOv004_PathJbBgStep1Ncg2, GX_LoadBG2Char);
    Ov004_LoadGraphics(gOv004_PathJbBgStep1Ncl2, GX_LoadBGPltt);
    Ov004_LoadGraphics(gOv004_PathJb2MenuNsc, GX_LoadBG2Scr);
    gOv004_TopMenuLitPalettes = Ov004_LoadFile(Ov004_GetLanguagePath(path.name), 0, 4);

    SET_BG_PRIORITY(REG_DB_BG0CNT, 3);
    SET_BG_PRIORITY(REG_DB_BG1CNT, 3);
    SET_BG_PRIORITY(REG_BG1CNT, 3);
    SET_BG_PRIORITY(REG_BG2CNT, 3);
}

void Ov004_FadeInTopMenu(void) {
    Ov004_StartFade(UI_FADE_FROM_WHITE, UI_TOP, UI_BG0, 8);
    Ov004_StartFade(UI_FADE_FROM_WHITE, UI_BOTTOM, UI_BG2 | UI_OBJ, 8);
    Ov004_ShowLayers(UI_TOP, UI_BG0);
    Ov004_ShowLayers(UI_BOTTOM, 0x14);
    Ov004_SetScreen(Ov004_WaitForTopMenuFade);
}

void Ov004_WaitForTopMenuFade(void) {
    if (Ov004_IsFading(UI_TOP)) {
        return;
    }
    if (Ov004_IsFading(UI_BOTTOM)) {
        return;
    }
    Ov004_EnterButtonBar(UI_BAR_BACK_OK);
    Ov004_SetScreen(Ov004_WaitForTopMenuBar);
}

void Ov004_WaitForTopMenuBar(void) {
    if (Ov004_GetBarResult() == -2) {
        return;
    }
    Ov004_UnlockButtonBar();
    Ov004_SetScreen(Ov004_RunTopMenu);
}

void Ov004_RunTopMenu(void) {
    Ov004_ReadTopMenuInput();
    Ov004_UpdateTopMenu();
    Ov004_HandleTopMenuAnswer();
}

/* Touch and key input for a two-button screen. A touch on either button selects it and redraws the
 * cursor frame; otherwise A confirms, B cancels, and the d-pad moves the selection. */
void Ov004_ReadTopMenuInput(void) {
    u32 i;

    for (i = 0; i < 2; i++) {
        if (Ov004_IsRectTouched(&gOv004_TopMenuButtons[i])) {
            Ov004_AnswerButtonBar(1);
            gOv004_TopMenuChoice = i;
            Ov004_ShowCursor(gOv004_TopMenuCursorRects[gOv004_TopMenuChoice].left,
                             gOv004_TopMenuCursorRects[gOv004_TopMenuChoice].right,
                             gOv004_TopMenuCursorRects[gOv004_TopMenuChoice].top,
                             gOv004_TopMenuCursorRects[gOv004_TopMenuChoice].bottom);
            return;
        }
    }

    if (Ov004_IsKeyPressed(UI_KEY_A)) {
        Ov004_AnswerButtonBar(1);
        return;
    }
    if (Ov004_IsKeyPressed(UI_KEY_B)) {
        Ov004_AnswerButtonBar(0);
        return;
    }
    if (Ov004_IsKeyRepeated(UI_KEY_UP)) {
        Ov004_MoveTopMenuCursor(1);
        return;
    }
    if (Ov004_IsKeyRepeated(UI_KEY_DOWN)) {
        Ov004_MoveTopMenuCursor(3);
        return;
    }
    if (Ov004_IsKeyRepeated(UI_KEY_LEFT)) {
        Ov004_MoveTopMenuCursor(0);
        return;
    }
    if (Ov004_IsKeyRepeated(UI_KEY_RIGHT)) {
        Ov004_MoveTopMenuCursor(2);
    }
}

void Ov004_UpdateTopMenu(void) {
}

void Ov004_HandleTopMenuAnswer(void) {
    switch (Ov004_GetBarResult()) {
    case 0:
        Ov004_PlaySound(UI_SOUND_BACK);
        Ov004_SetScreen(Ov004_FadeOutProgram);
        break;
    case 1:
        Ov004_PlaySound(UI_SOUND_DECIDE);
        Ov004_LightTopMenuChoice();
        Ov004_SetScreen(Ov004_CloseTopMenu);
        break;
    }
}

void Ov004_CloseTopMenu(void) {
    Ov004_LockButtonBar();
    Ov004_StartDelay(8);
    Ov004_SetScreen(Ov004_FadeOutTopMenu);
}

void Ov004_FadeOutTopMenu(void) {
    if (Ov004_IsFading(UI_TOP)) {
        return;
    }
    Ov004_StartFade(UI_FADE_TO_WHITE, UI_TOP, UI_BG0, 8);
    Ov004_StartFade(UI_FADE_TO_WHITE, UI_BOTTOM, UI_BG2 | UI_OBJ, 8);
    Ov004_SetScreen(Ov004_LeaveTopMenu);
}

void Ov004_LeaveTopMenu(void) {
    if (Ov004_IsFading(UI_TOP)) {
        return;
    }
    if (Ov004_IsFading(UI_BOTTOM)) {
        return;
    }
    Ov004_HideCursor();
    Ov004_CloseTopMessage();
    Ov004_FreeFile(gOv004_TopMenuLitPalettes);
    Ov004_HideLayers(UI_TOP, UI_BG0);
    Ov004_HideLayers(UI_BOTTOM, UI_BG2 | UI_OBJ);
    switch (gOv004_TopMenuChoice) {
    case 0:
        Ov004_SetScreenEntry(UI_STEPS_OPEN, UI_BAR_KEEP);
        Ov004_SetScreen(Ov004_OpenConnectionMenu);
        break;
    case 1:
        Ov004_SetScreenEntry(UI_STEPS_KEEP, UI_BAR_KEEP);
        Ov004_SetScreen(Ov004_OpenOptionsMenu);
        break;
    }
}

void Ov004_MoveTopMenuCursor(int mode) {
    if (mode == 1) {
        return;
    }
    if (mode == 3) {
        return;
    }
    gOv004_TopMenuChoice ^= 1;
    Ov004_PlaySound(UI_SOUND_CURSOR);
    Ov004_ShowCursor(gOv004_TopMenuCursorRects[gOv004_TopMenuChoice].left,
                     gOv004_TopMenuCursorRects[gOv004_TopMenuChoice].right,
                     gOv004_TopMenuCursorRects[gOv004_TopMenuChoice].top,
                     gOv004_TopMenuCursorRects[gOv004_TopMenuChoice].bottom);
}
