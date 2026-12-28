#include <nitro/os_irq.h>
#include <nitro/os_time.h>

typedef struct Node {
    struct Node *next;
} Node;

extern int SNDi_GetFinishedCommandTag(void);
extern int gSndFinishedCommandTag;
extern int gSNDi_ReplyReadIndex;
extern Node *gSndFlushedCommands[];
extern Node *gSndFreeCommandTail;
extern int gSndWaitingCommandListCount;
extern Node *gSndFreeCommands;

Node *SND_RecvCommandReply(int arg) {
    int saved;
    int v;
    Node *node;
    Node *tail;
    int idx;

    saved = OS_DisableIrq();
    if (arg & 1) {
        v = SNDi_GetFinishedCommandTag();
        if (gSndFinishedCommandTag == v) {
            do {
                OS_RestoreIrq(saved);
                OS_SpinWait(100);
                saved = OS_DisableIrq();
                v = SNDi_GetFinishedCommandTag();
            } while (gSndFinishedCommandTag == v);
        }
    } else {
        v = SNDi_GetFinishedCommandTag();
        if (gSndFinishedCommandTag == v) {
            OS_RestoreIrq(saved);
            return 0;
        }
    }
    idx = gSNDi_ReplyReadIndex;
    node = gSndFlushedCommands[idx];
    gSNDi_ReplyReadIndex = idx + 1;
    if (idx + 1 > 8) {
        gSNDi_ReplyReadIndex = 0;
    }
    tail = node;
    while (tail->next != 0) {
        tail = tail->next;
    }
    if (gSndFreeCommandTail != 0) {
        gSndFreeCommandTail->next = node;
    } else {
        gSndFreeCommands = node;
    }
    gSndFreeCommandTail = tail;
    gSndWaitingCommandListCount -= 1;
    gSndFinishedCommandTag += 1;
    OS_RestoreIrq(saved);
    return node;
}
