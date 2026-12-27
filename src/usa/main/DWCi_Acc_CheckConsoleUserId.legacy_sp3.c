#include <nitro/dwc_friend.h>

typedef struct {
    unsigned int f_0;
    unsigned int f_4;
} obj_t;

typedef struct {
    unsigned long long a;
    unsigned long long b;
    int valid;
} Ids;

extern void DWC_Auth_GetId(Ids *out);

int DWCi_Acc_CheckConsoleUserId(obj_t *p) {
    Ids ids;

    DWC_Auth_GetId(&ids);
    if (ids.valid) {
        return ids.a == DWCi_Acc_GetUserId(p);
    } else {
        return ids.b == DWCi_Acc_GetUserId(p);
    }
}
