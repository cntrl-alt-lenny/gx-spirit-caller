#pragma thumb on
#include "ov004_aoss.h"
/* Whether a message answers the request with the given id: the same address and
 * the next number. */
int func_ov004_021dccc8(AossId *sent, AossId *received) {
    int result = 0;
    int keyLength = func_ov004_021dbd08(data_ov004_0220a2f8);
    func_ov004_021dc020(received, 8, data_ov004_0220a2f8, keyLength);
    if (func_ov004_021dbe78(sent, received, 6) != 0)
        result = -1;
    else if (func_ov004_021dbd1c(sent->number) + 1 != func_ov004_021dbd1c(received->number))
        result = -2;
    return result;
}
