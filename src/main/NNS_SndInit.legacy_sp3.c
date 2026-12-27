#include "game/prototypes.h"

extern int data_021a4834;

typedef struct {
    void (*fn)(void);
    int unused;
} Callback0208725c;

extern Callback0208725c data_021a4838;
extern Callback0208725c data_021a4844;
extern void SND_Init(void);
extern void NNSi_SndPlayerInit(void);
extern signed char data_021a482c;
extern int data_021a4830;

void NNS_SndInit(void) {
    if (data_021a4834 != 0) {
        return;
    }
    data_021a4834 = 1;
    SND_Init();
    data_021a4838.fn = (void (*)(void)) BeginSleep_nns_snd_main;
    data_021a4838.unused = 0;
    data_021a4844.fn = (void (*)(void)) EndSleep_nns_snd_main;
    data_021a4844.unused = 0;
    func_0209a83c((int) &data_021a4838);
    func_0209a824((int) &data_021a4844);
    NNSi_SndInitResourceMgr();
    NNSi_SndCaptureInit();
    NNSi_SndPlayerInit();
    data_021a482c = -1;
    data_021a4830 = 1;
}
