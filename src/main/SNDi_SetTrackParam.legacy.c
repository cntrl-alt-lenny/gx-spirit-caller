#include <nitro/snd.h>

void SNDi_SetTrackParam(int tracks, int b, int param, int value, int flag) {
    PushCommand_impl(7, tracks | (flag << 24), b, param, value);
}
