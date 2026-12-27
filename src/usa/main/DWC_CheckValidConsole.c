#include <nitro/dwc_friend.h>

struct S307c {
    long long lo8;
    char pad[0x10];
};
extern void DWC_Auth_GetId(void *out);

int DWC_CheckValidConsole(char *r4) {
    struct S307c st;
    long long v;

    if (DWCi_Acc_GetFlag_DataType(r4 + 0x10) == 0) {
        return 1;
    }
    DWC_Auth_GetId(&st);
    if (*(int *)((char *)&st + 0x10) == 0) {
        return 0;
    }
    v = DWCi_Acc_GetUserId(r4 + 0x10);
    return st.lo8 == v;
}
