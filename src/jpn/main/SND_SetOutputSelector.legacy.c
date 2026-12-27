#include <nitro/snd.h>

void SND_SetOutputSelector(int a0, int a1, int a2, int a3) {
    PushCommand_impl(25, a0, a1, a2, a3);
}
