#pragma thumb on
#include "ov004_aoss.h"

/* Whether a message answers the request with the given id: the same address and
 * the next number. */
int Ov004_CheckAossAnswerId(AossId *sent, AossId *received) {
    int result = 0;
    int keyLength = Ov004_AossStrlen(gOv004_AossMaker);

    Ov004_ScrambleAossId(received, 8, gOv004_AossMaker, keyLength);
    if (Ov004_AossMemcmp(sent, received, 6) != 0) {
        result = -1;
    } else if (Ov004_AossNtohs(sent->number) + 1 != Ov004_AossNtohs(received->number)) {
        result = -2;
    }
    return result;
}
