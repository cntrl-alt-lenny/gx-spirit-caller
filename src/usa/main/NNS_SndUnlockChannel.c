#include "../game/sound_capture.h"
#include "../game/sound_commands.h"
#include "../game/sound_resources.h"

void NNS_SndUnlockChannel(int n) {
    if (n == 0) {
        return;
    }
    SND_UnlockChannel(n, 0);
    gSndLockedChannels &= ~n;
}
