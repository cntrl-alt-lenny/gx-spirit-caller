#include "../game/ov004_core.h"

/* It says what a touch does now: "Wait for opponent" or "Look for opponent". */
void Ov004_LoadFriendsButton(int isWaiting) {
    Ov004_LoadFriendsText(0, GameText_Get(isWaiting + TEXT_LIST), 128);
}
