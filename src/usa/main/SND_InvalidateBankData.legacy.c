/* SND_InvalidateBankData: StyleA -> 5-arg helper(31, a0, a1, 0, 0). */
#include <nitro/snd.h>

void SND_InvalidateBankData(int a0, int a1) {
    PushCommand_impl(31, a0, a1, 0, 0);
}
