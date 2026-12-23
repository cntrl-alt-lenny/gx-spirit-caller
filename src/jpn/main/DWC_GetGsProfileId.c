#include <nitro/dwc_friend.h>

typedef struct {
    char _pad[4];
    unsigned int f_4;
    unsigned int f_8;
} state_v_t;
typedef struct { char pad[0x24]; int f_24; } context_t;
/* The existing void signature omits the pointer forwarded in r0. */
extern int DWCi_Acc_GetGsProfileId(void *p);
extern int DWC_Acc_CheckFriendKey(unsigned long long id, int extra);
extern unsigned int DWC_Acc_FriendKeyToGsProfileId(unsigned long long id, int extra);
int DWC_GetGsProfileId(context_t *self, state_v_t *p) {
    unsigned long long id;
    switch (DWCi_Acc_GetFlag_DataType(p)) {
    case 2:
        id = DWCi_Acc_GetFriendKey(p);
        if (!DWC_Acc_CheckFriendKey(id, self->f_24)) return 0;
        return (int)DWC_Acc_FriendKeyToGsProfileId(id, self->f_24);
    case 3:
        return DWCi_Acc_GetGsProfileId(p);
    case 1:
        return -1;
    default:
        return 0;
    }
}
