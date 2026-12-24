#include "ov004_wifi.h"

extern int NNS_SndArcPlayerStartSeqArc(void **handle, void *archive, int sound);

void Ov004_PlaySound(int sound) {
    NNS_SndArcPlayerStartSeqArc(&gOv004_Sound->handle, 0, sound);
}
