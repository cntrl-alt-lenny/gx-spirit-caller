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
extern Node data_021a6940[];
extern Node *data_021a666c;
extern int data_021a6670, data_021a6674, data_021a6678, data_021a6680, data_021a6684, data_021a6688,
    data_021a668c;
extern void *data_021a667c;
extern unsigned char data_021a7940[];
extern unsigned char data_021a8128[];
extern Table data_021a66c0;
extern Table *data_021a81a0;

void SND_CommandInit(void) {
    int i;
    Node *p;

    InitPXI();
    data_021a666c = data_021a6940;
    p = data_021a6940;
    for (i = 0; i < 255; i++) {
        p->next = &data_021a6940[i + 1];
        p++;
    }
    *(int *)(data_021a7940 + 0x7e8) = 0;
    data_021a667c = data_021a8128;
    data_021a6674 = 0;
    data_021a6678 = 0;
    data_021a6688 = 0;
    data_021a6680 = 0;
    data_021a6684 = 0;
    data_021a668c = 1;
    data_021a6670 = 0;
    data_021a81a0 = &data_021a66c0;
    SNDi_InitSharedWork(&data_021a66c0);
    p = (Node *)SND_AllocCommand(1);
    if (p == 0) {
        return;
    }
    p->type = 0x1d;
    p->arg = data_021a81a0;
    SND_PushCommand((list_node_3_t *)p);
    SND_FlushCommand(1);
}
