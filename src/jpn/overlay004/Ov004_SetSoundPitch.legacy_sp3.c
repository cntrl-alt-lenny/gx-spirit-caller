#include "../game/sequence_player.h"
#include "ov004_wifi.h"

void Ov004_SetSoundPitch(int tracks, int pitch) {
    NNS_SndPlayerSetTrackPitch(&gOv004_Sound->handle, tracks, pitch);
}
