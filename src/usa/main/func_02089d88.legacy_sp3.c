#include <nnsys/snd_arc.h>
#include <nnsys/snd_arc_info.h>

extern int NNSi_SndArcLoadFile(int file, void *callback, void *archive, int arg0, int arg1);
extern void func_02089b24(int a, int b, int c, int d);

int func_02089d88(int file, int param1, int param2) {
    int result = NNS_SndArcGetFileAddress(file);
    if (result == 0) {
        void *archive;
        if (param2 != 0) {
            archive = NNS_SndArcGetCurrent();
        } else {
            archive = 0;
        }
        result = NNSi_SndArcLoadFile(file, (void *)func_02089b24, archive, file, param1);
        if (param2 != 0 && result != 0) {
            NNS_SndArcSetFileAddress(file, result);
        }
    }
    return result;
}
