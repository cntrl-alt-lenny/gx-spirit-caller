#pragma thumb on
#include "ov004_aoss.h"

/* Makes the id of each request: the console's address and a random number. */
void Ov004_MakeAossIds(int count, AossId *ids, u8 *mac) {
    int i;

    for (i = 0; i < count; i++) {
        Ov004_AossMemcpy(ids, mac, 6);
        ids->number = Ov004_AossRandom();
        ids->number = Ov004_AossHtons(ids->number);
        ids++;
    }
}
