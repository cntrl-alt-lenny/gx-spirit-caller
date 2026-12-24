/* func_02089ee8: identical cluster-33 shape to its siblings, differing
 * only in the pooled function pointer (SeqDisposeCallback).
 *   r = NNS_SndArcGetFileAddress(p0); if (r != 0) return r;
 *   arg2 = p2 ? NNS_SndArcGetCurrent() : 0;
 *   r = NNSi_SndArcLoadFile(p0, &SeqDisposeCallback, arg2, p0, p1);
 *   if (p2 != 0 && r != 0) NNS_SndArcSetFileAddress(p0, r);
 *   return r;
 */
#include <nnsys/snd_arc.h>

extern int  NNS_SndArcGetCurrent(void);
extern int  NNSi_SndArcLoadFile(int a, void *b, int c, int d, int e);
extern void SeqDisposeCallback(int a0, int a1, int a2, int a3);

int func_02089ee8(int p0, int p1, int p2) {
    int r;
    int arg2;

    r = NNS_SndArcGetFileAddress(p0);
    if (r != 0) goto tail;

    if (p2 == 0) {
        arg2 = 0;
    } else {
        arg2 = NNS_SndArcGetCurrent();
    }

    r = NNSi_SndArcLoadFile(p0, (void *)&SeqDisposeCallback, arg2, p0, p1);
    if (p2 != 0 && r != 0) {
        NNS_SndArcSetFileAddress(p0, r);
    }
tail:
    return r;
}
