/* NNSi_SndArcLoadSeq: resolve a node via NNS_SndArcGetSeqInfo, validate via
 * NNSi_SndArcLoadBank, then dispatch to func_02089ee8 (odd a1) or NNS_SndArcGetFileAddress
 * (even a1), writing the result through an optional out-param.
 */

#include <nnsys/snd_arc_info.h>

typedef struct {
    void *f_0;
    unsigned short f_4;
} node_t;

extern int NNSi_SndArcLoadBank(int a, int b, int c, int d, int e);
extern int func_02089ee8(void *a, int b, int c);
extern int NNS_SndArcGetFileAddress(void *a);

int NNSi_SndArcLoadSeq(int a0, int a1, int a2, int a3, int *outp) {
    node_t *n = NNS_SndArcGetSeqInfo(a0);
    if (n == 0) {
        return 2;
    }
    int result = NNSi_SndArcLoadBank(n->f_4, a1, a2, a3, 0);
    if (result != 0) {
        return result;
    }
    int val;
    if (a1 & 1) {
        val = func_02089ee8(n->f_0, a2, a3);
        if (val == 0) {
            return 6;
        }
    } else {
        val = NNS_SndArcGetFileAddress(n->f_0);
    }
    if (outp != 0) {
        *outp = val;
    }
    return 0;
}
