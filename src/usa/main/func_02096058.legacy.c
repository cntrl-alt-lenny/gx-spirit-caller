extern int func_020951dc(void);
extern int func_020951f0(void);
extern void func_02092800(void *ptr, int size);

typedef struct Node {
    int f0;
    struct Node *next;
    char pad[0x10];
    void *link;
} Node;

typedef struct {
    Node *head;
    void *tail;
} Slot;

typedef struct {
    char pad[0x18];
    Slot slot[1];
} Obj;

void func_02096058(Obj *o, int i, Node *t) {
    Slot *slot;
    Node *head;
    Node *n;
    func_020951f0();
    head = o->slot[i].head;
    if (head != 0) {
        if (t == head) {
            func_020951dc();
            return;
        }
        slot = &o->slot[i];
        n = head->link;
        if ((Node *)slot == n) {
            head->link = o->slot[i].tail;
            func_02092800(o->slot[i].head, 0x3c);
        } else {
            if (n != 0) {
                do {
                    Node *nx = n->next;
                    if ((Node *)slot == nx) break;
                    n = nx;
                } while (n != 0);
            }
            n->next = o->slot[i].tail;
            func_02092800(n, 8);
        }
    }
    {
        void *old = t->link;
        t->link = &o->slot[i];
        o->slot[i].tail = old;
        o->slot[i].head = t;
    }
    func_020951dc();
    func_02092800(o, 0x3c);
    func_02092800(t, 0x3c);
}
