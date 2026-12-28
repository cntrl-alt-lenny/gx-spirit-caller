/* NNSi_SndArcLoadSeq: resolve a node via NNS_SndArcGetSeqInfo, load its bank with
 * NNSi_SndArcLoadBank, then dispatch to Snd_GetOrLoadSequence (odd a1) or NNS_SndArcGetFileAddress
 * (even a1), writing the result through an optional out-param.
 */

#include <nnsys/snd_arc.h>
#include <nnsys/snd_arc_info.h>

typedef struct {
    void *f_0;
    unsigned short f_4;
} node_t;

extern int NNSi_SndArcLoadBank(int id, unsigned int flags, int c, int d, int *out);
extern int Snd_GetOrLoadSequence(void *a, int b, int c);

int NNSi_SndArcLoadSeq(int sequence, int flags, int a2, int a3, int *out) {
    node_t *n = NNS_SndArcGetSeqInfo(sequence);
    if (n == 0) {
        return 2;
    }
    int result = NNSi_SndArcLoadBank(n->f_4, flags, a2, a3, 0);
    if (result != 0) {
        return result;
    }
    int val;

    if (flags & 1) {
        val = Snd_GetOrLoadSequence(n->f_0, a2, a3);
        if (val == 0) {
            return 6;
        }
    } else {
        val = NNS_SndArcGetFileAddress((unsigned int)n->f_0);
    }
    if (out != 0) {
        *out = val;
    }
    return 0;
}
