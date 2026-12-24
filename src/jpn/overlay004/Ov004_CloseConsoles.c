/* JPN: sprites is at 0x02211230, 0x260 bytes earlier than in EUR. */
#include "../game/ov004_core.h"

int Ov004_CloseConsoles(void) {
    Ov004_CloseUpperScreen();
    Ov004_FreeSprites(&gOv004_Scene.sprites);
    return 1;
}
