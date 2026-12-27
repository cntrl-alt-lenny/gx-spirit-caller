#include "../game/ov004_core.h"

void Ov004_CloseFriends(void) {
    Ov004_FreeSprites(&gOv004_Scene.sprites);
}
