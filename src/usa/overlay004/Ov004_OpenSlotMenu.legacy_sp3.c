#include "ov004_wifi.h"

#define MENU_ENTRIES 4

/* A side of the frame around the current entry. */
#define CURSOR_SIDE(table) table[Ov004_HasOption(OPTION_JAPANESE)][gOv004_SlotMenuItem][0]

extern s8 gOv004_SlotMenuItem;      /* entry the cursor is on */
extern s8 gOv004_SlotMenuLastItem;      /* entry it goes back to when it leaves the first one */
extern u8 gOv004_SlotMenuChosen;      /* whether an entry was chosen */
extern const s8 gOv004_SlotMenuDigitPlaces[]; /* by language: place of the number in the message */
/* The members by their own symbols: check_references.py refuses base + offset. */
/* Where the frame is drawn: left, top, right and bottom. */
extern const UiRectColumn gOv004_SlotMenuCursorRects[2][MENU_ENTRIES];
extern const UiRectColumn gOv004_SlotMenuCursorTop[2][MENU_ENTRIES];
extern const UiRectColumn gOv004_SlotMenuCursorRight[2][MENU_ENTRIES];
extern const UiRectColumn gOv004_SlotMenuCursorBottom[2][MENU_ENTRIES];

/* Loads the menu's pictures. */
extern void Ov004_LoadSlotMenu(void);
extern void Ov004_FadeInSlotMenu(void);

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
    Ov004_OpenTopMessage(MSG_SLOT_MENU, gOv004_SlotMenuDigitPlaces[Ov004_GetLanguage()],
                         profile->slot + 1);
    Ov004_EnterStep(UI_STEP_2);
    Ov004_ShowCursor(CURSOR_SIDE(gOv004_SlotMenuCursorRects),
                     CURSOR_SIDE(gOv004_SlotMenuCursorRight),
                     CURSOR_SIDE(gOv004_SlotMenuCursorTop),
                     CURSOR_SIDE(gOv004_SlotMenuCursorBottom));
    Ov004_SetScreen(Ov004_FadeInSlotMenu);
}
