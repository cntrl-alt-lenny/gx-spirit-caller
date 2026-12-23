typedef struct Node2 Node2;
struct Node2 { char pad[0x1c]; int result; Node2 *next; };
typedef Node2 Item;
typedef struct Owner { char pad[0x1d8]; unsigned int state; char pad1dc[0x240]; int pending; char pad420[4]; Node2 *head; } Owner;
typedef Owner Root2;
extern void func_020552b0(void *p);
extern int func_020561f0(int *ctx);
extern int func_020581d0(Owner **pp, int key);
extern void func_02058654(Owner **pp, int flag);
extern int func_020588e0(void **a0);
extern int func_0205bc98(Root2 **pp, Node2 **out, int key);
extern void func_0205bce4(Owner **pp, Item *item);
extern int func_0205bea4(Owner **pp, Item *item);
extern int func_0205c7bc(Owner **pp);
extern int func_0205d9d4(Owner **pp);
extern void func_020a6c60(const char *expr, const char *file, const char *func, int line);
extern char data_020ffc70[], data_020ffd68[], data_020ffd70[];
int func_02056034(Owner **pp, int wait) {
    Owner *o = *pp;
    int result = 0;
    Node2 *node;
    int again;
    int ret;
    if (o->state > 4) func_020a6c60(data_020ffc70, data_020ffd68, 0, 0x1b5);
    if (o->state == 1) {
        do {
            result = func_020588e0((void **)pp);
            again = result == 0 && wait != 0 && o->state == 1;
            if (again) func_020552b0((void *)10);
        } while (again);
        if (result != 0) {
            if (func_0205bc98(pp, &node, 1)) node->result = 4;
            else func_020a6c60(data_020ffd70, data_020ffd68, 0, 0x1db);
        }
    }
    if (o->state == 2 || o->state == 3) {
        if (result == 0) result = func_020561f0((int *)pp);
        if (result == 0) result = func_0205c7bc(pp);
    }
    if (result == 0) result = func_0205d9d4(pp);
    node = o->head;
    while (node != 0) {
        if (node->result == 0) node = node->next;
        else {
            func_0205bea4(pp, node);
            { Node2 *old = node; node = node->next; func_0205bce4(pp, old); }
        }
    }
    ret = func_020581d0(pp, wait);
    if (ret != 0) return ret;
    if (o->pending != 0) func_02058654(pp, 0);
    return result;
}
