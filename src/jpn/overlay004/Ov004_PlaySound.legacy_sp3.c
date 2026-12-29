#include "../game/sound_files.h"
#include "ov004_wifi.h"

void Ov004_PlaySound(int sound) {
    NNS_SndArcPlayerStartSeqArc(&gOv004_Sound->handle, 0, sound);
}
