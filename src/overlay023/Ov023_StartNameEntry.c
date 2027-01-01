#include "game/save.h"
#include "game/ov005_core.h"
#include "game/ov023_core.h"
#include <nitro/mi.h>

#define PLAYER_NAME_SIZE 0x14       /* one byte less than gSave.name has */

/* First step: loads the texts, forgets the name and gives it to the keyboard. */
int Ov023_StartNameEntry(void) {
    CardData_SetWork(&gOv023_GameText);
    CardData_Load(gSave.language);
    GameText_Load(gSave.language);
    MI_CpuFill8(gSave.name, 0, PLAYER_NAME_SIZE);
    Ov005_SetKeyboardText(gSave.name, KEYBOARD_CONFIRMED_NAME);
    return 1;
}
