#include "../game/sound_capture.h"
#include "../game/sound_commands.h"
#include <nitro/snd.h>

void BeginSleep_nns_snd_main(void *arg) {
    int saved;

    NNSi_SndCaptureBeginSleep();
    SND_StopTimer(0, 0, 0, 0);
    saved = SND_GetCurrentCommandTag();
    SND_FlushCommand(1);
    SND_WaitForCommandProc(saved);
}
