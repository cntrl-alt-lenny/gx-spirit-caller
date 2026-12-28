#include "../game/datagrams.h"

/* The order of the early messages: by sequence. */
int Gt2_CompareMessageSerials(void *a, void *b) {
    return Gt2_CompareSequences(((Gt2EarlyMessage *)a)->sequence,
                                ((Gt2EarlyMessage *)b)->sequence);
}
