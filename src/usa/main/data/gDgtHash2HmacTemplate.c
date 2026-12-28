#include "../../game/digest_tables.h"

/* The first six of the seven words of a DigestCallbacks: a 20-byte digest and a 64-byte block.
 * DGT_Hash2CalcHmac copies all seven words, so it also reads the word after this array. */

unsigned int gDgtHash2HmacTemplate[6] = {
    0x00000014,
    0x00000040,
    0x00000000,
    0x00000000,
    0x00000000,
    0x00000000,
};
