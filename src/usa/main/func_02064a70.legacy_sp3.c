typedef struct { unsigned char len; unsigned char family; unsigned short port; int address; } SockAddr;
typedef struct { void **items; int count; int extra; int a3; int a4; } Obj;
typedef struct { void **items; int count; } Self02054684;
typedef struct Q { int field0; unsigned short field4; } Q_02064d88;
typedef struct { Q_02064d88 *q; } T_02064d88;
typedef struct {
    int sock; int address; unsigned short port; unsigned short pad;
    Obj *list; void *array; char gap[0x10]; int param;
    char gap2[0x10]; int size1; int size2; int tail;
} State;
extern int func_02045398(int a);
/* This caller supplies only the allocation pointer to the four-argument thunk. */
extern int func_02045364();
extern void func_020540d4(void *p);
extern void *func_02054144(int elemSize, int count, int extra);
extern void func_02054610(Self02054684 *self);
extern Obj *func_0205468c(int elemSize, int count, int capacity, int a3, int a4, int extra);
extern void func_02054bbc(int a, unsigned char *b, int *c);
extern int func_02054d88(int sock, SockAddr *addr, unsigned char len);
extern int func_02054dfc(int unused0);
/* The original passes three arguments despite the current no-argument wrapper definition. */
extern int func_02054e18(int domain, int type, int protocol);
extern void func_020552ac(void);
extern int func_02064cd4(int *p);
extern int func_02064ce4(int **a0, int **a1);
extern int func_02064d14(T_02064d88 *p, unsigned int divisor);
extern int func_02064d88(char *name, int *addr, unsigned short *port);
extern void *func_020a72e0(void *dst, int value, int size);
static inline void clear_address(int value, void *p) { int *q = p; q[0] = value; q[1] = value; }
int func_02064a70(State **out, char *name, int size1, int size2, int param) {
    State *s;
    unsigned short port;
    SockAddr addr;
    int address;
    int len;
    func_020552ac();
    if (size2 == 0) size2 = 0x10000;
    if (size1 == 0) size1 = 0x10000;
    if (func_02064d88(name, &address, &port) == 0) return 4;
    s = (State *)func_02045398(0x44);
    if (s == 0) return 1;
    func_020a72e0(s, 0, 0x44);
    s->sock = -1;
    s->size2 = size2;
    s->size1 = size1;
    s->param = param;
    s->list = func_0205468c(4, 0x20, 2, (int)func_02064d14, (int)func_02064ce4, 0);
    if (s->list == 0) { func_02045364(s); return 1; }
    s->array = func_02054144(4, 4, (int)func_02064cd4);
    if (s->array == 0) { func_02054610((Self02054684 *)s->list); func_02045364(s); return 1; }
    s->sock = func_02054e18(2, 2, 0);
    if (s->sock == -1) { func_02054610((Self02054684 *)s->list); func_020540d4(s->array); func_02045364(s); return 3; }
    clear_address(0, &addr);
    addr.family = 2;
    addr.address = address;
    addr.port = ((port >> 8) & 0xff) | ((port << 8) & 0xff00);
    if (func_02054d88(s->sock, &addr, 8) == -1) { func_02054dfc(s->sock); func_02054610((Self02054684 *)s->list); func_020540d4(s->array); func_02045364(s); return 3; }
    len = 8;
    func_02054bbc(s->sock, (unsigned char *)&addr, &len);
    s->address = addr.address;
    s->port = ((addr.port >> 8) & 0xff) | ((addr.port << 8) & 0xff00);
    *out = s;
    return 0;
}






