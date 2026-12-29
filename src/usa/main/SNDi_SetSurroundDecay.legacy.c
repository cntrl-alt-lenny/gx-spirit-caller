#include "../game/sound_commands.h"
#include <nitro/snd.h>

void SNDi_SetSurroundDecay(int decay) {
    PushCommand_impl(22, decay, 0, 0, 0);
}
