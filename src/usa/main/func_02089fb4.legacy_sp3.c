typedef struct Node {
    int f0;
    struct Node *next;
    char pad[0x10];
    void *link;
} Node;
typedef struct { Node *head; void *tail; } Slot;
typedef struct { char pad[0x18]; Slot slot[1]; } Obj;
typedef struct { unsigned int id; unsigned short ids[4]; } Group;
typedef struct { unsigned int low24 : 24; unsigned int hibyte : 8; } Packed;
extern unsigned int func_02088f3c(unsigned int idx);
extern void *func_02089178(int idx);
extern void *func_020891dc(int idx);
extern int func_020898d8(void *a, void *q, int key, int c, int d);
extern int func_02089d88(void *param0, int param1, int param2);
extern int func_02089f18(int a0, unsigned int a1, int a2, int a3, int *a4);
extern void func_02096058(Obj *o, int i, Node *t);
int func_02089fb4(int id, unsigned int flags, int a2, int a3, int *out) {
    Group *group = func_020891dc(id);
    int result;
    int i;
    int child;
    Packed *p;
    int error;
    if (group == 0) return 4;
    if (flags & 2) {
        result = func_02089d88((void *)group->id, a2, a3);
        if (result == 0) return 8;
    } else {
        result = func_02088f3c(group->id);
    }
    for (i = 0; i < 4; i++) {
        if (group->ids[i] == 0xffff) continue;
        p = func_02089178(group->ids[i]);
        if (p == 0) return 5;
        error = func_02089f18(group->ids[i], flags, a2, a3, &child);
        if (error != 0) return error;
        if ((p->hibyte & 1) && (flags & 4)) {
            if (func_020898d8((void *)child, (void *)result, i, p->low24, a2) == 0) return 9;
        }
        if (result != 0 && child != 0) func_02096058((Obj *)result, i, (Node *)child);
    }
    if (out != 0) *out = result;
    return 0;
}
