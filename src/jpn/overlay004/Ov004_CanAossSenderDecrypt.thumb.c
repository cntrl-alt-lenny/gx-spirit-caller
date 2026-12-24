#pragma thumb on
#include "ov004_aoss.h"

/* Whether the sender of a message with these flags can decrypt. */
int Ov004_CanAossSenderDecrypt(int flags) {
    int result = 0;

    if ((flags & 0x10) != 0) {
        result = 1;
    }
    return result;
}
