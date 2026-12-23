#include "../game/ov023_core.h"
#include <nitro/mi.h>

#define PLAYER_NAME_SIZE 0x14
#define KEYBOARD_MODE 4

extern char data_021058a9[];                /* the player's name in the saved game */

extern int func_ov005_021acf10(char *text, int mode);   /* the text that the keyboard edits */

/* First step: loads the texts, forgets the name and gives it to the keyboard. */
int Ov023_StartNameEntry(void) {
    func_0202ada4(gOv023_GameText);
    func_0202adc8(data_02104e6c.language);
    func_0202c01c(data_02104e6c.language);
    MI_CpuFill8(data_021058a9, 0, PLAYER_NAME_SIZE);
    func_ov005_021acf10(data_021058a9, KEYBOARD_MODE);
    return 1;
}
