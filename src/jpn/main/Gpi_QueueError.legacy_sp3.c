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
    char pad0[0x1a4];
    Pair key;
    char pad1[0x26c];
    int x418;
    int x41c;
    char pad2[0x18];
    Node *head;
    Node *tail;
} Owner;

typedef struct {
    char pad[0x18];
    int x18;
} Src;

typedef struct {
    int arg;
    int x4;
    Owner *owner;
    int kind;
} Data;

extern void *GsMem_Alloc(int size);
extern int Gpi_QueueCallback(Owner **pp, Pair key, int a3, Src *src, int a5);
extern void Assert_Fail(const char *expr, const char *file, const char *func, int line);
extern char data_021001d4[], data_021001a0[], data_021001e8[], data_02100200[];

void Gpi_QueueError(Owner **context, int arg, int kind) {
    Owner *o = *context;
    Pair key;
    Data *data;

    if (o == 0) {
        Assert_Fail(data_021001d4, data_021001a0, 0, 0x23);
    }
    if (arg == 0) {
        Assert_Fail(data_021001e8, data_021001a0, 0, 0x24);
    }
    if (kind != 1 && kind != 0) {
        Assert_Fail(data_02100200, data_021001a0, 0, 0x25);
    }
    if (kind == 1) {
        o->x41c = 1;
    }
    key = o->key;
    if (key.a == 0) {
        return;
    }
    data = (Data *)GsMem_Alloc(0x10);
    if (data != 0) {
        data->arg = arg;
        data->kind = kind;
        data->x4 = o->x418;
        data->owner = o;
    }
    Gpi_QueueCallback(context, key, (int)data, 0, 1);
}
