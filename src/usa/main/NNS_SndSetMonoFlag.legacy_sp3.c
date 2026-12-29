#include "../game/sequence_player.h"
#include "../game/sound_commands.h"

void NNS_SndSetMonoFlag(int n) {
    if (n != 0) {
        SND_SetMasterPan(0x40);
    } else {
        SND_ResetMasterPan();
    }
}
