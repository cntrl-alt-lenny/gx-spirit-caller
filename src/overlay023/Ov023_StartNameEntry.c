#include "game/ov023_core.h"
#include <nitro/mi.h>

#define PLAYER_NAME_SIZE 0x14
#define KEYBOARD_MODE 4

extern char data_02105989[];                /* the player's name in the saved game */

extern int func_ov005_021ad018(char *text, int mode);   /* the text that the keyboard edits */

/* First step: loads the texts, forgets the name and gives it to the keyboard. */
int Ov023_StartNameEntry(void) {
    func_0202adf8(gOv023_GameText);
    func_0202ae1c(data_02104f4c.language);
    func_0202c070(data_02104f4c.language);
    MI_CpuFill8(data_02105989, 0, PLAYER_NAME_SIZE);
    func_ov005_021ad018(data_02105989, KEYBOARD_MODE);
    return 1;
}
