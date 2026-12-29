#include "../game/sound_commands.h"
#include <nitro/snd.h>

void SNDi_SetTrackParam(int playerNumber, int trackMask, int param, int value, int flag) {
    PushCommand_impl(7, playerNumber | (flag << 24), trackMask, param, value);
}
