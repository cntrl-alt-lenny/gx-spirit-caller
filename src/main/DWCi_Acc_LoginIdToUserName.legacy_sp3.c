#include <nitro/dwc_friend.h>
#include <nitro/os_format.h>

extern unsigned int DWCi_Acc_GetPlayerId(void *a0);
extern void DWCi_Acc_U64ToString32(unsigned long long v, int bits, char *out);
extern char data_020ffa9c[];

void DWCi_Acc_LoginIdToUserName(void *login, unsigned int a1, char *out) {
    char buf[0x2c];

    DWCi_Acc_U64ToString32(DWCi_Acc_GetUserId(login), 0x2b, buf + 0x0);
    DWCi_Acc_U64ToString32((unsigned long long)DWCi_Acc_GetPlayerId(login), 0x20, buf + 0x15);

    OS_SNPrintf(out, 0x15, data_020ffa9c, buf + 0x0,
                (a1 >> 24) & 0xff, (a1 >> 16) & 0xff,
                (a1 >> 8) & 0xff, a1 & 0xff,
                buf + 0x15);
}
