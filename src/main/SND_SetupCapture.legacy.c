#include <nitro/snd.h>

void SND_SetupCapture(int a0, int a1, int a2, int a3, int a4, int a5, int a6) {
    PushCommand_impl(17, a2, a3, (a0 << 31) | (a1 << 30) | (a4 << 29) | (a5 << 28) | (a6 << 27), 0);
}
