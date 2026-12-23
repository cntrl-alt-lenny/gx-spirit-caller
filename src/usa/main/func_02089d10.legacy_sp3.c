/* func_02089d10: if NNS_SndArcGetFileAddress(obj0) is nonzero, returns it
 * immediately. Otherwise picks a context (0 if !flag, else
 * NNS_SndArcGetCurrent()), registers via NNSi_SndArcLoadFile(obj0, &func_02089aec,
 * ctx, obj0, obj1), and if flag and the result are both nonzero,
 * notifies NNS_SndArcSetFileAddress(obj0, result). Returns the result.
 */
#include <nnsys/snd_arc.h>
#include <nnsys/snd_arc_info.h>

extern int NNSi_SndArcLoadFile(int a0, void *fn, void *a2, int a3, int a4);
extern void func_02089aec(int, int, int, int);

int func_02089d10(int obj0, int obj1, int flag) {
    int result;
    void *ctx;

    result = NNS_SndArcGetFileAddress(obj0);
    if (result != 0) {
        goto end;
    }

    if (flag == 0) {
        ctx = 0;
    } else {
        ctx = NNS_SndArcGetCurrent();
    }

    result = NNSi_SndArcLoadFile(obj0, (void *)func_02089aec, ctx, obj0, obj1);

    if (flag != 0 && result != 0) {
        NNS_SndArcSetFileAddress(obj0, result);
    }

end:
    return result;
}
