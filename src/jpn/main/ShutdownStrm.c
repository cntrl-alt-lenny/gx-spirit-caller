#include <nnsys/fnd.h>

extern char data_021a5058[];
extern void NNS_SndFreeAlarm(int bit);

void ShutdownStrm(char *a0) {
    NNS_SndFreeAlarm(*(int *)(a0 + 0x40));
    NNS_FndRemoveListObject(data_021a5058, a0);
    *(int *)(a0 + 0x24) &= ~1;
}
