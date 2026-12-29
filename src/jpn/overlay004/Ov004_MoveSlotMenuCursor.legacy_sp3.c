#include "../game/ov004_cursor_moves.h"
#include "ov004_wifi.h"
#include "ov004_setup_tables.h"

#define MENU_ENTRIES 4
#define CURSOR_RECT gOv004_SlotMenuCursorRects[Ov004_HasOption(OPTION_JAPANESE)][gOv004_SlotMenuItem]

extern s8 gOv004_SlotMenuLastItem;
extern s8 gOv004_SlotMenuItem;
extern u8 gOv004_SlotMenuChosen;
extern void *gOv004_SlotMenuLitPalettes;
extern const UiRect gOv004_SlotMenuButtons[2][MENU_ENTRIES];
extern char gOv004_PathJbBgStep2Ncg2[];
extern char gOv004_PathYbBgStep2Ncl2[];
extern char gOv004_PathJb3WayNsc[];
extern void Ov004_LoadSlotMenu(void);
extern void Ov004_FadeInSlotMenu(void);

const UiRect gOv004_SlotMenuCursorRects[2][4] = {
    {
        { 6, 30, 234, 78 },
        { 6, 98, 112, 146 },
        { 0, 0, 0, 0 },
        { 128, 98, 234, 146 },
    },
    {
        { 6, 30, 234, 78 },
        { 6, 98, 86, 146 },
        { 102, 98, 182, 146 },
        { 198, 98, 234, 146 },
    },
};

/* Opens the menu of one connection. */
void Ov004_OpenSlotMenu(void) {
    WifiProfile *profile = Ov004_GetProfile();

    gOv004_SlotMenuChosen = FALSE;
    if (gOv004_SlotMenuLastItem == 0) {
        gOv004_SlotMenuLastItem = 1;
    }
    if (Ov004_GetLanguage()) {
        if (gOv004_SlotMenuItem == 2) {
            gOv004_SlotMenuItem = 0;
        }
        if (gOv004_SlotMenuLastItem == 2) {
            gOv004_SlotMenuLastItem = 1;
        }
    }
    Ov004_LoadSlotMenu();
    Ov004_ShowSlotSettingsTitle();
    Ov004_OpenTopMessage(MSG_SLOT_MENU, gOv004_SlotMenuDigitPlaces.values[Ov004_GetLanguage()],
                         profile->slot + 1);
    Ov004_EnterStep(UI_STEP_2);
    Ov004_ShowCursor(CURSOR_RECT.left,
                     CURSOR_RECT.right,
                     CURSOR_RECT.top,
                     CURSOR_RECT.bottom);
    Ov004_SetScreen(Ov004_FadeInSlotMenu);
}

void Ov004_LoadSlotMenu(void) {
    UiPath22 path = gOv004_PathYbBgStep21Ncl2.path;

    Ov004_LoadGraphics(gOv004_PathJbBgStep2Ncg2, GX_LoadBG2Char);
    Ov004_LoadGraphics(gOv004_PathYbBgStep2Ncl2, GX_LoadBGPltt);
    Ov004_LoadGraphics(gOv004_PathJb3WayNsc, GX_LoadBG2Scr);
    gOv004_SlotMenuLitPalettes = Ov004_LoadFile(Ov004_GetLanguagePath(path.name), 0, 4);

    SET_BG_PRIORITY(REG_DB_BG0CNT, 3);
    SET_BG_PRIORITY(REG_DB_BG1CNT, 3);
    SET_BG_PRIORITY(REG_BG1CNT, 3);
    SET_BG_PRIORITY(REG_BG2CNT, 3);
}

void Ov004_FadeInSlotMenu(void) {
    Ov004_StartFade(UI_FADE_FROM_WHITE, UI_TOP, UI_BG0, 8);
    Ov004_StartFade(UI_FADE_FROM_WHITE, UI_BOTTOM, UI_BG2 | UI_OBJ, 8);
    Ov004_ShowLayers(UI_TOP, UI_BG0);
    Ov004_ShowLayers(UI_BOTTOM, 0x14);
    Ov004_SetScreen(Ov004_WaitForSlotMenuFade);
}

void Ov004_WaitForSlotMenuFade(void) {
    if (Ov004_IsFading(UI_TOP)) {
        return;
    }
    if (Ov004_IsFading(UI_BOTTOM)) {
        return;
    }
    Ov004_EnterButtonBar(UI_BAR_BACK_OK);
    Ov004_SetScreen(Ov004_WaitForSlotMenuBar);
}

void Ov004_WaitForSlotMenuBar(void) {
    if (Ov004_GetBarResult() == -2) {
        return;
    }
    Ov004_UnlockButtonBar();
    Ov004_SetScreen(Ov004_RunSlotMenu);
}

void Ov004_RunSlotMenu(void) {
    Ov004_ReadSlotMenuInput();
    Ov004_UpdateSlotMenu();
    Ov004_HandleSlotMenuAnswer();
}

/* Handles stylus and buttons on the connection's menu. */
void Ov004_ReadSlotMenuInput(void) {
    u32 i;

    for (i = 0; i < MENU_ENTRIES; i++) {
        if (Ov004_IsRectTouched(&gOv004_SlotMenuButtons[Ov004_HasOption(OPTION_JAPANESE)][i])) {
            Ov004_AnswerButtonBar(1);
            gOv004_SlotMenuItem = i;
            Ov004_ShowCursor(CURSOR_RECT.left,
                             CURSOR_RECT.right,
                             CURSOR_RECT.top,
                             CURSOR_RECT.bottom);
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
        Ov004_MoveSlotMenuCursor(UI_MOVE_UP);
        return;
    }
    if (Ov004_IsKeyRepeated(UI_KEY_DOWN)) {
        Ov004_MoveSlotMenuCursor(UI_MOVE_DOWN);
        return;
    }
    if (Ov004_IsKeyRepeated(UI_KEY_LEFT)) {
        Ov004_MoveSlotMenuCursor(UI_MOVE_LEFT);
        return;
    }
    if (Ov004_IsKeyRepeated(UI_KEY_RIGHT)) {
        Ov004_MoveSlotMenuCursor(UI_MOVE_RIGHT);
    }
}

void Ov004_UpdateSlotMenu(void) {
}

void Ov004_HandleSlotMenuAnswer(void) {
    switch (Ov004_GetBarResult()) {
    case 0:
        Ov004_PlaySound(UI_SOUND_BACK);
        break;
    case 1:
        Ov004_PlaySound(UI_SOUND_DECIDE);
        Ov004_LightSlotMenuChoice();
        gOv004_SlotMenuChosen = 1;
        break;
    default:
        return;
    }
    Ov004_SetScreen(Ov004_CloseSlotMenu);
}

void Ov004_CloseSlotMenu(void) {
    Ov004_LockButtonBar();
    Ov004_StartDelay(8);
    Ov004_SetScreen(Ov004_FadeOutSlotMenu);
}

void Ov004_FadeOutSlotMenu(void) {
    if (Ov004_IsFading(UI_TOP)) {
        return;
    }
    if (gOv004_SlotMenuChosen != 0) {
        Ov004_CloseButtonBar();
    }
    Ov004_StartFade(UI_FADE_TO_WHITE, UI_TOP, UI_BG0, 8);
    Ov004_StartFade(UI_FADE_TO_WHITE, UI_BOTTOM, UI_BG2 | UI_OBJ, 8);
    Ov004_SetScreen(Ov004_LeaveSlotMenu);
}

/* Leaves the connection's menu for the chosen screen once it has faded out. */
void Ov004_LeaveSlotMenu(void) {
    if (Ov004_IsFading(UI_TOP)) {
        return;
    }
    if (Ov004_IsFading(UI_BOTTOM)) {
        return;
    }
    if (!Ov004_IsButtonBarNotClosing()) {
        return;
    }
    Ov004_HideCursor();
    Ov004_CloseTopMessage();
    Ov004_FreeFile(gOv004_SlotMenuLitPalettes);
    Ov004_HideLayers(UI_TOP, UI_BG0);
    Ov004_HideLayers(UI_BOTTOM, UI_BG2 | UI_OBJ);
    if (!gOv004_SlotMenuChosen) {
        Ov004_SetScreenEntry(UI_STEPS_CHANGE, UI_BAR_KEEP);
        Ov004_SetScreen(Ov004_OpenConnectionMenu);
        return;
    }
    switch (gOv004_SlotMenuItem) {
    case 0:
        Ov004_SetScreenEntry(UI_STEPS_CHANGE, UI_BAR_OPEN);
        Ov004_SetScreen(Ov004_OpenAccessPointSearch);
        break;
    case 1:
        Ov004_SetScreenEntry(UI_STEPS_CHANGE, UI_BAR_OPEN);
        Ov004_SetScreen(Ov004_OpenAossSearch);
        break;
    case 2:
        Ov004_SetScreenEntry(UI_STEPS_CHANGE, UI_BAR_OPEN);
        Ov004_SetScreen(Ov004_OpenWarpStep1);
        break;
    case 3:
        Ov004_SetScreenEntry(UI_STEPS_CHANGE, UI_BAR_KEEP);
        Ov004_SetScreenArgs(0, 0);
        Ov004_SetSlotSettingsOrigin(1);
        Ov004_SetScreen(Ov004_OpenSlotSettings);
        break;
    }
}

void Ov004_MoveSlotMenuCursor(int dir) {
    int cur = gOv004_SlotMenuItem;
    int next = gOv004_SlotMenuMoves[Ov004_HasOption(OPTION_JAPANESE)][cur][dir];

    if (next == SLOT_STAY) {
        return;
    }
    if (next == 0) {
        gOv004_SlotMenuLastItem = cur;
    }
    if (next == SLOT_PREVIOUS) {
        gOv004_SlotMenuItem = gOv004_SlotMenuLastItem;
    } else {
        gOv004_SlotMenuItem = next;
    }
    Ov004_PlaySound(UI_SOUND_CURSOR);
    Ov004_ShowCursor(CURSOR_RECT.left,
                     CURSOR_RECT.right,
                     CURSOR_RECT.top,
                     CURSOR_RECT.bottom);
}
