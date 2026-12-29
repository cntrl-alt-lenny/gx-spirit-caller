#include "../game/sequence_player.h"
#include "ov004_wifi.h"

void Ov004_StopSound(void) {
    NNS_SndPlayerStopSeq(&gOv004_Sound->handle, 0);
}
