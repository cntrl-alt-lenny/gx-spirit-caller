#include "../game/sequence_player.h"
#include "../game/sound_commands.h"
#include "../game/library_objects.h"
#include "../game/prototypes.h"

extern int gSndInitialized;

extern PmCallback gSndBeginSleepCallback;
extern PmCallback gSndWakeCallbackInfo;
extern signed char data_021a474c;
extern int data_021a4750;

void NNS_SndInit(void) {
    if (gSndInitialized != 0) {
        return;
    }
    gSndInitialized = 1;
    SND_Init();
    gSndBeginSleepCallback.func = BeginSleep_nns_snd_main;
    gSndBeginSleepCallback.arg = 0;
    gSndWakeCallbackInfo.func = EndSleep_nns_snd_main;
    gSndWakeCallbackInfo.arg = 0;
    Pm_PrependSleepCallback(&gSndBeginSleepCallback);
    Pm_AppendWakeCallback(&gSndWakeCallbackInfo);
    NNSi_SndInitResourceMgr();
    NNSi_SndCaptureInit();
    NNSi_SndPlayerInit();
    data_021a474c = -1;
    data_021a4750 = 1;
}
