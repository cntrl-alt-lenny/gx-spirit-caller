#include <nitro/os_cache.h>
#include <nitro/os_irq.h>
#include <nitro/os_time.h>
#include <nitro/pxi.h>

extern void RequestCommandProc(void);

typedef struct Node {
    struct Node *next;
} Node;

extern Node *SND_RecvCommandReply(int);
extern Node *gSndPendingCommandHead, *gSndCommandListTail;
extern int gSndSentListWriteIndex, gSndWaitingCommandListCount, gSndCurrentCommandTag;
extern Node *gSndFlushedCommands[];
extern char gSndCommandPool[];

int SND_FlushCommand(int flags) {
    int saved = OS_DisableIrq();

    if (gSndPendingCommandHead == 0) {
        OS_RestoreIrq(saved);
        return 1;
    }
    if (gSndWaitingCommandListCount >= 8) {
        if (!(flags & 1)) {
            OS_RestoreIrq(saved);
            return 0;
        }
        do {
            SND_RecvCommandReply(1);
        } while (gSndWaitingCommandListCount >= 8);
    }
    DC_FlushRange(gSndCommandPool, 0x1800);
    if (PXI_SendWordByFifo(7, (int)gSndPendingCommandHead, 0) < 0) {
        if (!(flags & 1)) {
            OS_RestoreIrq(saved);
            return 0;
        }
        if (PXI_SendWordByFifo(7, (int)gSndPendingCommandHead, 0) < 0) {
            do {
                OS_RestoreIrq(saved);
                OS_SpinWait(100);
                saved = OS_DisableIrq();
            } while (PXI_SendWordByFifo(7, (int)gSndPendingCommandHead, 0) < 0);
        }
    }
    if (flags & 2) {
        RequestCommandProc();
    }
    gSndFlushedCommands[gSndSentListWriteIndex] = gSndPendingCommandHead;
    gSndSentListWriteIndex++;
    if (gSndSentListWriteIndex > 8) {
        gSndSentListWriteIndex = 0;
    }
    gSndPendingCommandHead = 0;
    gSndCommandListTail = 0;
    gSndWaitingCommandListCount++;
    gSndCurrentCommandTag++;
    OS_RestoreIrq(saved);
    return 1;
}
