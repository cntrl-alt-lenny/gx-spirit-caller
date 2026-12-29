#include "../game/sequence_player.h"
#include "../game/sound_capture.h"
#include "../game/sound_commands.h"
#include <nitro/snd.h>
#include <nnsys/snd.h>

void NNS_SndStopSoundAll(void) {
    int x;

    NNS_SndPlayerStopSeqAll(0);
    Snd_StopActiveStreams(0);
    NNSi_SndCaptureStop();
    SNDi_SetSurroundDecay(0);
    SND_StopTimer(0xffff, 0xffff, 0xffff, 0);
    x = SND_GetCurrentCommandTag();
    SND_FlushCommand(1);
    SND_WaitForCommandProc(x);
}
