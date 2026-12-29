#include "../game/digest_tables.h"
#include "../game/dwc_account.h"

typedef struct {
    int profileId;   /* sp[0] */
    unsigned int gameCode;   /* sp[4] */
} FriendKeyInput;

unsigned long long DWC_Acc_CreateFriendKey(int profileId, unsigned int gameCode) {
    unsigned char work[0x100];
    FriendKeyInput rec;
    rec.profileId = profileId;
    rec.gameCode = gameCode;
    MATHi_CRC8InitTable(work, 7);
    {
        unsigned int h = MATH_CalcCRC8(work, &rec, 8) & 0x7f;
        return ((unsigned long long)h << 32) | (unsigned int)profileId;
    }
}
