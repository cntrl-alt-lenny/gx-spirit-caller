/* Ov002_QueueDeckShuffle: pack a card-list word + a flag into Ov002_QueueCommand
 * (27 band-callers; tail-call). Splits the duel's randomSeed into its low
 * and high u16 halves (args 2 and 3) and OR-folds a 0x8000 "set" bit (from
 * arg0) with the 0x54 command code into arg 1.
 */
#include "../game/ov002_duel.h"

extern void Ov002_QueueCommand(unsigned short a, unsigned short b,
                               unsigned short c, unsigned short d);

void Ov002_QueueDeckShuffle(int arg0) {
    unsigned int v = data_ov002_022cf08c.randomSeed;
    Ov002_QueueCommand((unsigned short)((arg0 ? 0x8000 : 0) | 0x54),
                               (unsigned short)v,
                               (unsigned short)(v >> 16),
                               0);
}
