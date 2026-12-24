#include "../game/ov005_core.h"
#include "../game/ov023_core.h"
#include <nitro/mi.h>

#define PLAYER_NAME_SIZE 0x14

extern char data_021058a9[];                /* the player's name in the saved game */

/* First step: loads the texts, forgets the name and gives it to the keyboard. */
int Ov023_StartNameEntry(void) {
    CardData_SetWork(gOv023_GameText);
    CardData_Load(gSave.language);
    GameText_Load(gSave.language);
    MI_CpuFill8(data_021058a9, 0, PLAYER_NAME_SIZE);
    Ov005_SetKeyboardText(data_021058a9, KEYBOARD_CONFIRMED_NAME);
    return 1;
}
