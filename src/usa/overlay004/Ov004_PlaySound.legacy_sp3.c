#include "ov004_wifi.h"

extern int NNS_SndArcPlayerStartSeqArc(SndHandle *handle, int seqArcNo, int index);

void Ov004_PlaySound(int sound) {
    NNS_SndArcPlayerStartSeqArc(&gOv004_Sound->handle, 0, sound);
}
