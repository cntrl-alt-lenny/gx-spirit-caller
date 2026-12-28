#include <nitro/dwc_friend.h>

extern void OS_GetLowEntropyData(unsigned int *out);

#include "../game/console_ids.h"

typedef struct {
    int flags;
    int idLow;
} Node;

extern void DWCi_Acc_SetUserId(Node *node, unsigned long long id);
extern void DWCi_Acc_SetPlayerId(void *loginId, int playerId);

void DWCi_Acc_CreateTempLoginId(void *self) {
    ConsoleIds ids;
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
    if (ids.isValid != 0) {
        DWCi_Acc_SetUserId(self, ids.userId);
    } else {
        DWCi_Acc_SetUserId(self, ids.newUserId);
    }
    result = seed * 0x5d588b656c078965ULL + 0x269ec3ULL;
    DWCi_Acc_SetPlayerId(self, (int)(result >> 32));
    DWCi_Acc_SetFlag_DataType(self, 1);
}
