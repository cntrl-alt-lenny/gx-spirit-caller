#include "ov004_wifi.h"

extern int Ov004_RunAossClient(AossParams *params);

/* Runs AOSS once. Returns 1 if it worked; 0 if no access point was found (result 1) or the retries
 * ran out at one of the three stages (3 to 5), and the search goes on; else 2. */
int Ov004_RunAoss(void) {
    if (Ov004_RunAossClient(gOv004_Aoss) == 0) {
        gOv004_AossDone = TRUE;
        return 1;
    }
    /* The second test is "result is 3, 4 or 5"; written that way the code differs. */
    if (gOv004_Aoss->result == 1 || (u8)(gOv004_Aoss->result + 0xfd) <= 2) {
        return 0;
    }
    return 2;
}
