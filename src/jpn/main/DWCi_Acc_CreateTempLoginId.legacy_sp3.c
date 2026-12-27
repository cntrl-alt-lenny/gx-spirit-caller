#include <nitro/dwc_friend.h>

extern void OS_GetLowEntropyData(unsigned int *out);

typedef struct {
    unsigned long long a;
    unsigned long long b;
    int useFirst;
} Ids;

typedef struct {
    int flags;
    int idLow;
} Node;

extern void DWC_Auth_GetId(Ids *out);
extern void DWCi_Acc_SetUserId(Node *node, unsigned long long id);
extern void DWCi_Acc_SetPlayerId(void *self, int value);

void DWCi_Acc_CreateTempLoginId(void *self) {
    Ids ids;
    unsigned int buf[8];
    unsigned int i;
    unsigned long long seed;
    unsigned long long result;

    OS_GetLowEntropyData(buf);
    for (i = 1; i < 8; i++) {
        buf[i] ^= * (&buf[i] - 1);
    }
    seed = buf[7];
    DWC_Auth_GetId(&ids);
    if (ids.useFirst != 0) {
        DWCi_Acc_SetUserId(self, ids.a);
    } else {
        DWCi_Acc_SetUserId(self, ids.b);
    }
    result = seed * 0x5d588b656c078965ULL + 0x269ec3ULL;
    DWCi_Acc_SetPlayerId(self, (int)(result >> 32));
    DWCi_Acc_SetFlag_DataType(self, 1);
}
