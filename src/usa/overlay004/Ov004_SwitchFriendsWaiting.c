/* USA: the address at offset 0x3000 in the scene is 0x0220e2a0, 0x260 earlier than in EUR. */
#include "../game/ov004_core.h"

void Ov004_SwitchFriendsWaiting(void) {
    ConnectScene *scene = &gOv004_Scene;

    if (gOv004_Scene.isWaiting != 0) {
        scene->isWaiting = 0;
    } else {
        scene->isWaiting = 1;
        scene->isOpponentKnown = 0;
        scene->unk7c = 0;
        scene->answer = ANSWER_NONE;
    }
    PLAY_SOUND(SOUND_DECIDE);
}
