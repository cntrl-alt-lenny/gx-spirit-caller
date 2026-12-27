#include <nitro/snd.h>

void SND_SetMasterPan(int pan) {
    PushCommand_impl(24, pan, 0, 0, 0);
}
