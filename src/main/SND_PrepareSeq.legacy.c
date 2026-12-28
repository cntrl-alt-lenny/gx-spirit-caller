#include <nitro/snd.h>

/* data and bank are the addresses of the sequence data and of the bank; offset is where in the
 * data it starts. */
void SND_PrepareSeq(int player, int data, int offset, int bank) {
    PushCommand_impl(2, player, data, offset, bank);
}
