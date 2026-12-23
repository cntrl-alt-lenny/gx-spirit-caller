#include <nitro/os_format.h>

extern unsigned long long DWCi_Acc_GetUserId(void);
extern unsigned int DWCi_Acc_GetPlayerId(void *a0);
extern void DWCi_Acc_U64ToString32(unsigned long long v, int code, char *buf);
extern char data_020ff9bc[];

void DWCi_Acc_LoginIdToUserName(void *a0, unsigned int a1, char *a2) {
    char buf[0x2c];

    DWCi_Acc_U64ToString32(DWCi_Acc_GetUserId(), 0x2b, buf + 0x0);
    DWCi_Acc_U64ToString32((unsigned long long)DWCi_Acc_GetPlayerId(a0), 0x20, buf + 0x15);

    OS_SNPrintf(a2, 0x15, data_020ff9bc, buf + 0x0,
                (a1 >> 24) & 0xff, (a1 >> 16) & 0xff,
                (a1 >> 8) & 0xff, a1 & 0xff,
                buf + 0x15);
}
