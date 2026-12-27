#include <nitro/os_cache.h>
#include <nitro/os_irq.h>
#include <nitro/os_time.h>
#include <nitro/pxi.h>

extern void RequestCommandProc(void);

typedef struct Node {
    struct Node *next;
} Node;

extern Node *SND_RecvCommandReply(int);
extern Node *data_021a6674, *data_021a6678;
extern int data_021a6684, data_021a6688, data_021a668c;
extern Node *data_021a6690[];
extern char data_021a6940[];

int SND_FlushCommand(int flags) {
    int saved = OS_DisableIrq();

    if (data_021a6674 == 0) {
        OS_RestoreIrq(saved);
        return 1;
    }
    if (data_021a6688 >= 8) {
        if (!(flags & 1)) {
            OS_RestoreIrq(saved);
            return 0;
        }
        do {
            SND_RecvCommandReply(1);
        } while (data_021a6688 >= 8);
    }
    DC_FlushRange(data_021a6940, 0x1800);
    if (PXI_SendWordByFifo(7, (int)data_021a6674, 0) < 0) {
        if (!(flags & 1)) {
            OS_RestoreIrq(saved);
            return 0;
        }
        if (PXI_SendWordByFifo(7, (int)data_021a6674, 0) < 0) {
            do {
                OS_RestoreIrq(saved);
                OS_SpinWait(100);
                saved = OS_DisableIrq();
            } while (PXI_SendWordByFifo(7, (int)data_021a6674, 0) < 0);
        }
    }
    if (flags & 2) {
        RequestCommandProc();
    }
    data_021a6690[data_021a6684] = data_021a6674;
    data_021a6684++;
    if (data_021a6684 > 8) {
        data_021a6684 = 0;
    }
    data_021a6674 = 0;
    data_021a6678 = 0;
    data_021a6688++;
    data_021a668c++;
    OS_RestoreIrq(saved);
    return 1;
}
