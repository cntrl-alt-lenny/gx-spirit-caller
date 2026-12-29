#include "../game/sound_capture.h"
#include "../game/sound_commands.h"
#include "../game/sound_resources.h"

int NNS_SndLockChannel(int mask) {
    if (mask == 0) {
        return 1;
    }
    if (mask & gSndLockedChannels) {
        return 0;
    }
    SND_LockChannel(mask, 0);
    gSndLockedChannels |= mask;
    return 1;
}
