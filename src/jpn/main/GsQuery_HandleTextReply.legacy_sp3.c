#include <runtime/string_compare.h>

typedef struct Node Node;
struct Node {
    char pad[0x14];
    unsigned char flags;
    char pad15[7];
    int time;
    Node *next;
};
typedef struct List {
    Node *head;
    Node *tail;
    int count;
} List;
typedef struct Obj Obj;
struct Obj {
    char pad[8];
    List list;
    char pad14[0x30];
    void (*cb)(Obj *, int, Node *, int);
    int arg;
};
extern unsigned char gGsQueryFinalTag[];
extern void GsServer_ParseTextFields(Node *rec, unsigned char *);
extern int Gs_GetMilliseconds(void);
extern int GsQuery_RemoveServer(List *list, Node *key);
void GsQuery_HandleTextReply(Obj *o, Node *n, unsigned char *p, int unused3) {
    int found = strstr(p, gGsQueryFinalTag) != 0;
    GsServer_ParseTextFields(n, p);
    if (!found) return;
    if (n->flags & 4) n->flags |= 0x41;
    else n->flags |= 0x42;
    n->flags &= 0xf3;
    n->time = Gs_GetMilliseconds() - n->time;
    GsQuery_RemoveServer(&o->list, n);
    o->cb(o, 0, n, o->arg);
}
