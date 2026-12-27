/* NNSi_SndArcLoadSeq: resolve a node via NNS_SndArcGetSeqInfo, validate via
 * NNSi_SndArcLoadBank, then dispatch to func_02089e00 (odd a1) or NNS_SndArcGetFileAddress
 * (even a1), writing the result through an optional out-param.
 */

#include <nnsys/snd_arc_info.h>

typedef struct {
    void *f_0;
    unsigned short f_4;
} node_t;

extern int NNSi_SndArcLoadBank(int id, int flags, int c, int d, int out);
extern int func_02089e00(void *a, int b, int c);
extern int NNS_SndArcGetFileAddress(void *idx);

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
        val = func_02089e00(n->f_0, a2, a3);
        if (val == 0) {
            return 6;
        }
    } else {
        val = NNS_SndArcGetFileAddress(n->f_0);
    }
    if (out != 0) {
        *out = val;
    }
    return 0;
}
