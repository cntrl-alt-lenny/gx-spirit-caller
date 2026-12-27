typedef struct {
    int a;
    int b;
} Pair;

typedef struct Node Node;
struct Node {
    Pair key;
    int x8;
    int xc;
    int x10;
    Node *next;
};

typedef struct {
    char _pad0[0x438];
    Node *head;
    Node *tail;
} Owner;

typedef struct {
    char _pad0[0x18];
    int x18;
} Src;

extern void *GsMem_Alloc(int size);
extern void Gpi_SetErrorString(void *context, char *message);
extern char data_021001c4[];

int Gpi_QueueCallback(Owner **pp, Pair key, int a3, Src *src, int a5) {
    Owner *o = *pp;
    Node *n = (Node *)GsMem_Alloc(0x18);

    if (n == 0) {
        Gpi_SetErrorString(pp, data_021001c4);
        return 1;
    }
    n->key = key;
    n->x8 = a3;
    if (src != 0) {
        n->x10 = src->x18;
    } else {
        n->x10 = 0;
    }
    n->xc = a5;
    n->next = 0;
    if (o->head == 0) {
        o->head = n;
    }
    if (o->tail != 0) {
        o->tail->next = n;
    }
    o->tail = n;
    return 0;
}
