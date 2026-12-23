typedef unsigned char u8;

struct List { int head; int tail; };
struct Node { char pad[0x3d]; u8 prio; };

extern struct List data_021a4788;
extern struct Node *func_0207cef4(struct List *l, struct Node *prev);
extern void func_0207cf74(struct List *l, struct Node *at, struct Node *n);

void func_020876e0(struct Node *n)
{
    struct Node *p = func_0207cef4(&data_021a4788, 0);
    if (p != 0) {
        do {
            if (n->prio < p->prio) {
                break;
            }
            p = func_0207cef4(&data_021a4788, p);
        } while (p != 0);
    }
    func_0207cf74(&data_021a4788, p, n);
}
