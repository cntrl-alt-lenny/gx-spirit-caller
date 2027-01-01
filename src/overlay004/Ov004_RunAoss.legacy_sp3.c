#include "ov004_wifi.h"

extern int Ov004_RunAossClient(AossParams *params);

/* Runs AOSS once. Returns 1 if it worked; 0 if no access point was found or one of the three
 * requests got no answer, and the search goes on; else 2. */
int Ov004_RunAoss(void) {
    if (Ov004_RunAossClient(gOv004_Aoss) == 0) {
        gOv004_AossDone = TRUE;
        return 1;
    }
    /* The second test is "result is one of AOSS_RESULT_NO_ANSWER_1 to _3"; written that way the
     * code differs. */
    if (gOv004_Aoss->result == AOSS_RESULT_NOT_FOUND || (u8)(gOv004_Aoss->result + 0xfd) <= 2) {
        return 0;
    }
    return 2;
}
