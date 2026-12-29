#include "../game/sound_archive.h"

SndArc *NNS_SndArcSetCurrent(SndArc *archive) {
    SndArc *old = gSndArcCurrent;
    gSndArcCurrent = archive;
    return old;
}
