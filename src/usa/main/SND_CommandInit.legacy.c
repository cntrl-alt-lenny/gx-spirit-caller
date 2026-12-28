#include <nitro/snd.h>

typedef struct list_node_3 {
    struct list_node_3 *next;
} list_node_3_t;

typedef struct {
    short slots[16];
    int count;
} Entry;

typedef struct {
    int a;
    int b;
    short c;
    short d;
    char pad[0x14];
    Entry ent[16];
    short tail[16];
} Table;

typedef struct Node {
    struct Node *next;
    int type;
    void *arg;
    int pad[3];
} Node;

extern void InitPXI(void);
extern void SND_PushCommand(list_node_3_t *command);
extern int SND_AllocCommand(int a);
extern void SNDi_InitSharedWork(Table *t);
extern Node gSndCommandPool[];
extern Node *gSndFreeCommands;
extern int gSndFinishedCommandTag, gSndPendingCommandHead, gSndCommandListTail, gSNDi_ReplyReadIndex, gSndSentListWriteIndex, gSndWaitingCommandListCount,
    gSndCurrentCommandTag;
extern void *gSndFreeCommandTail;
extern unsigned char data_021a7940[];
extern unsigned char gSndCommandPool_Last[];
extern Table gSndSharedWorkBuffer;
extern Table *gSndSharedWork;

void SND_CommandInit(void) {
    int i;
    Node *p;

    InitPXI();
    gSndFreeCommands = gSndCommandPool;
    p = gSndCommandPool;
    for (i = 0; i < 255; i++) {
        p->next = &gSndCommandPool[i + 1];
        p++;
    }
    *(int *)(data_021a7940 + 0x7e8) = 0;
    gSndFreeCommandTail = gSndCommandPool_Last;
    gSndPendingCommandHead = 0;
    gSndCommandListTail = 0;
    gSndWaitingCommandListCount = 0;
    gSNDi_ReplyReadIndex = 0;
    gSndSentListWriteIndex = 0;
    gSndCurrentCommandTag = 1;
    gSndFinishedCommandTag = 0;
    gSndSharedWork = &gSndSharedWorkBuffer;
    SNDi_InitSharedWork(&gSndSharedWorkBuffer);
    p = (Node *)SND_AllocCommand(1);
    if (p == 0) {
        return;
    }
    p->type = 0x1d;
    p->arg = gSndSharedWork;
    SND_PushCommand((list_node_3_t *)p);
    SND_FlushCommand(1);
}
