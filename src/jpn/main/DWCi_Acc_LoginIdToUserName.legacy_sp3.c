#include <nitro/dwc_friend.h>
#include <nitro/os_format.h>

extern int DWCi_Acc_GetPlayerId(void *loginId);
extern void DWCi_Acc_U64ToString32(unsigned long long v, int bits, char *out);
extern char gDwcUserNameFormat[];

/* Writes the user name: the user ID, the four letters of the game code and the player ID. */
void DWCi_Acc_LoginIdToUserName(void *loginId, unsigned int gameCode, char *userName) {
    char ids[0x2c]; /* the user ID's text, and from 0x15 on the player ID's */

    DWCi_Acc_U64ToString32(DWCi_Acc_GetUserId(loginId), 0x2b, ids + 0x0);
    DWCi_Acc_U64ToString32((unsigned int)DWCi_Acc_GetPlayerId(loginId), 0x20, ids + 0x15);

    OS_SNPrintf(userName, 0x15, gDwcUserNameFormat, ids + 0x0,
                (gameCode >> 24) & 0xff, (gameCode >> 16) & 0xff,
                (gameCode >> 8) & 0xff, gameCode & 0xff,
                ids + 0x15);
}
