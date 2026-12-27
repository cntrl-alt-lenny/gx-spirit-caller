#include "../game/prototypes.h"

extern int data_021a4754;

typedef struct {
    void (*fn)(void);
    int unused;
} Callback0208725c;

extern Callback0208725c data_021a4758;
extern Callback0208725c data_021a4764;
extern void SND_Init(void);
extern void NNSi_SndPlayerInit(void);
extern signed char data_021a474c;
extern int data_021a4750;

void NNS_SndInit(void) {
    if (data_021a4754 != 0) {
        return;
    }
    data_021a4754 = 1;
    SND_Init();
    data_021a4758.fn = (void (*)(void)) BeginSleep_nns_snd_main;
    data_021a4758.unused = 0;
    data_021a4764.fn = (void (*)(void)) EndSleep_nns_snd_main;
    data_021a4764.unused = 0;
    func_0209a748((int) &data_021a4758);
    func_0209a730((int) &data_021a4764);
    NNSi_SndInitResourceMgr();
    NNSi_SndCaptureInit();
    NNSi_SndPlayerInit();
    data_021a474c = -1;
    data_021a4750 = 1;
}
