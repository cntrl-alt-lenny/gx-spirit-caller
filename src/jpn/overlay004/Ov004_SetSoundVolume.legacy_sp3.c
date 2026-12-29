#include "../game/sequence_player.h"
#include "ov004_wifi.h"

void Ov004_SetSoundVolume(int volume) {
    NNS_SndPlayerSetVolume(&gOv004_Sound->handle, volume);
}
