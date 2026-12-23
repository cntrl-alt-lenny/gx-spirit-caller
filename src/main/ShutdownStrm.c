/* ShutdownStrm: NNS_SndFreeAlarm(a0->f40); NNS_FndRemoveListObject(&tbl, a0); clear a0->f24 bit0. */
#include <nnsys/fnd.h>

extern char data_021a5138[];
extern void NNS_SndFreeAlarm(int);
void ShutdownStrm(char *a0){
    NNS_SndFreeAlarm(*(int *)(a0 + 0x40));
    NNS_FndRemoveListObject(data_021a5138, a0);
    *(int *)(a0 + 0x24) &= ~1;
}
