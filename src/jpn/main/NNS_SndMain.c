#include "../game/sequence_player.h"
#include "../game/sound_capture.h"
#include "../game/sound_commands.h"
#include "../game/sound_files.h"
#include <nitro/snd.h>

void NNS_SndMain(void) {
    int i = 0;
    while (SND_RecvCommandReply(i) != 0) {
    }
    NNSi_SndPlayerMain();
    NNSi_SndCaptureMain();
    NNSi_SndArcStrmMain();
    SND_FlushCommand(0);
}
