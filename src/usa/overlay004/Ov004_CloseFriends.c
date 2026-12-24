/* USA: sprites is at 0x02211230, 0x260 bytes earlier than in EUR. */
#include "../game/ov004_core.h"

void Ov004_CloseFriends(void) {
    Ov004_FreeSprites(&gOv004_Scene.sprites);
}
