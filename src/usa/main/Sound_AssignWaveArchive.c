#include "../game/sound_commands.h"
#include <nnsys/snd_arc.h>

#include "../game/sound.h"

struct SndBank;
struct SndWaveArc;

int Sound_AssignWaveArchive(SoundBankInfo *a, SoundWaveArcInfo *b) {
    struct SndBank *pa;
    struct SndWaveArc *pb;

    pa = NNS_SndArcGetFileAddress(a->fileId);
    if (pa == 0) {
        return 0;
    }
    pb = NNS_SndArcGetFileAddress(b->fileId);
    if (pb == 0) {
        return 0;
    }
    SND_AssignWaveArc(pa, 0, pb);
    return 1;
}
