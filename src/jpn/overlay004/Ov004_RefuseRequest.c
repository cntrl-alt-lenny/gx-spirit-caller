#include "../game/ov004_core.h"

void Ov004_RefuseRequest(void) {
    u16 command = PACKET_REFUSE;

    Wireless_Send(CHANNEL_LIST, &command, sizeof(command));
    gOv004_Scene.isOpponentKnown = 0;
    --gOv004_Scene.step;
    PLAY_SOUND(SOUND_RETURN);
}
