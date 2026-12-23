typedef unsigned char u8;

typedef struct Node {
    struct Node *prev;
    struct Node *next;
    void (*func)(struct Node *node, void *arg);
    void *arg;
    u8 priority;
    u8 flag;
    char pad12[2];
} Node;

typedef struct Entry {
    void *pool;
    void *pool4;
    char pad8[8];
    Node *head;
    char pad14[0xc];
    Node end;
    int count;
    u8 active;
    char pad39[7];
} Entry;

extern Entry *data_ov004_02293cec;
extern Node *func_ov004_021fe914(void *pool);
extern void func_ov004_02200a54(int index, Node *node);

void func_ov004_02200b7c(int index) {
    Node *node;
    Node *task;
    int i;

    if (!data_ov004_02293cec[index].active) {
        return;
    }
    for (node = data_ov004_02293cec[index].head; node != &data_ov004_02293cec[index].end; node = node->next) {
        node->func(node, node->arg);
    }
    for (i = 0; i < data_ov004_02293cec[index].count; i++) {
        task = func_ov004_021fe914(data_ov004_02293cec[index].pool4);
        if (task == 0) {
            return;
        }
        func_ov004_02200a54(index, task);
    }
}
