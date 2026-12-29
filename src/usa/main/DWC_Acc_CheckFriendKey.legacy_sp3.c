#include "../game/digest_tables.h"
#include "../game/dwc_account.h"

int DWC_Acc_CheckFriendKey(unsigned long long id, int extra) {
    unsigned int key[2];
    unsigned char work[0x100];
    long long h;
    if (id & 0x80000000) {
        return 0;
    }
    key[0] = (unsigned int)id;
    key[1] = extra;
    MATHi_CRC8InitTable(work, 7);
    h = MATH_CalcCRC8(work, key, 8) & 0x7f;
    return h == (id >> 32);
}
