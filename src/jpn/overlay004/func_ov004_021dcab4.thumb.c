#pragma thumb on
#include "ov004_aoss.h"
/* Whether a message answers the request with the given id: the same address and
 * the next number. */
int func_ov004_021dcab4(AossId *sent, AossId *received) {
    int result = 0;
    int keyLength = func_ov004_021dbaf4(data_ov004_0220a098);
    func_ov004_021dbe0c(received, 8, data_ov004_0220a098, keyLength);
    if (func_ov004_021dbc64(sent, received, 6) != 0)
        result = -1;
    else if (func_ov004_021dbb08(sent->number) + 1 != func_ov004_021dbb08(received->number))
        result = -2;
    return result;
}
