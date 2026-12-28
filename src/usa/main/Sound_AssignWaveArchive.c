#include <nnsys/snd_arc.h>

typedef struct {
    unsigned int id : 24;
    unsigned int flags : 8;
} ref_02039990_t;

struct SndBank;
struct SndWaveArc;
extern void SND_AssignWaveArc(struct SndBank *bank, int slot, struct SndWaveArc *waveArc);

int Sound_AssignWaveArchive(int *a, ref_02039990_t *b) {
    void *pa;
    void *pb;

    pa = NNS_SndArcGetFileAddress(*a);
    if (pa == 0) {
        return 0;
    }
    pb = NNS_SndArcGetFileAddress(b->id);
    if (pb == 0) {
        return 0;
    }
    SND_AssignWaveArc(pa, 0, pb);
    return 1;
}
