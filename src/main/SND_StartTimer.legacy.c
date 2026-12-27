#include <nitro/snd.h>

void SND_StartTimer(int channels, int capture, int alarms, int a3) {
    PushCommand_impl(12, channels, capture, alarms, a3);
}
