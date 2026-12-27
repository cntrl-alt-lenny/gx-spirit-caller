#include <nitro/snd.h>

void SNDi_SetPlayerParam(int player, int param, int value, int a3) {
    PushCommand_impl(6, player, param, value, a3);
}
