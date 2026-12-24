typedef struct Node Node;
struct Node {
    char          _pad_00[0x14];
    unsigned char flags;
    char          _15[0x7];
    unsigned int  time;
    Node         *next;
};

typedef struct List List;
struct List {
    Node *head;
    Node *tail;
    int   count;
};

typedef struct obj_02067f3c obj_02067f3c_t;

struct obj_02067f3c {
    char           _0[0x8];
    List           list;
    char           _14[0x18];
    unsigned char  types[0x14];
    int            count;
    void         (*cb)(obj_02067f3c_t *o, int ev, Node *n, int arg);
    int            arg;
};

extern int data_02101848[];
extern int func_0206b3d8(signed char *s, int n);
extern void func_02068ae0(void *p0, void *p1, void *rec);
extern void func_020685b4(Node *rec, signed char *p, int len);
extern unsigned int Gs_GetMilliseconds(void);
extern int func_0206830c(List *list, Node *key);

void func_02067ec8(obj_02067f3c_t *o, Node *rec, signed char *p, int len) {
    int i;
    int n;

    if (*p != 0) {
        return;
    }
    p += 5;
    len -= 5;
    if (rec->flags & 4) {
        for (i = 0; i < o->count; i++) {
            n = func_0206b3d8(p, len);
            if (n < 0) {
                break;
            }
            func_02068ae0(rec, (void *)data_02101848[o->types[i]], p);
            p += n;
            len -= n;
        }
        rec->flags |= 0x41;
    } else {
        func_020685b4(rec, p, len);
        rec->flags |= 0x43;
    }
    rec->flags &= 0xf3;
    rec->time = Gs_GetMilliseconds() - rec->time;
    func_0206830c(&o->list, rec);
    o->cb(o, 0, rec, o->arg);
}
