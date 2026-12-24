#include "ov004_wifi.h"

extern int Ov004_RunAossClient(AossParams *params);

/* Runs AOSS to its end. Returns 1 if it worked, 0 if there was nothing to join or it was stopped,
 * else 2. */
int Ov004_RunAoss(void) {
    if (Ov004_RunAossClient(gOv004_Aoss) == 0) {
        gOv004_AossDone = TRUE;
        return 1;
    }
    if (gOv004_Aoss->result == 1 || (u8)(gOv004_Aoss->result + 0xfd) <= 2) {
        return 0;
    }
    return 2;
}
