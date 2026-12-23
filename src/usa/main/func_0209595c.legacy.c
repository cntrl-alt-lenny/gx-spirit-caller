typedef struct list_node_3 { struct list_node_3 *next; } list_node_3_t;
typedef struct { short slots[16]; int count; } Entry;
typedef struct { int a; int b; short c; short d; char pad[0x14]; Entry ent[16]; short tail[16]; } Table;
typedef struct Node { struct Node *next; int type; void *arg; int pad[3]; } Node;
extern void func_02095324(void);
extern int func_02095584(int x);
extern void func_02095744(list_node_3_t *arg);
extern int func_0209578c(int a);
extern void func_02095b54(Table *t);
extern Node data_021a6940[];
extern Node *data_021a666c;
extern int data_021a6670, data_021a6674, data_021a6678, data_021a6680, data_021a6684, data_021a6688, data_021a668c;
extern void *data_021a667c;
extern unsigned char data_021a7940[];
extern unsigned char data_021a8128[];
extern Table data_021a66c0;
extern Table *data_021a81a0;
void func_0209595c(void) {
    int i;
    Node *p;
    func_02095324();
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
    func_02095b54(&data_021a66c0);
    p = (Node *)func_0209578c(1);
    if (p == 0) return;
    p->type = 0x1d;
    p->arg = data_021a81a0;
    func_02095744((list_node_3_t *)p);
    func_02095584(1);
}




