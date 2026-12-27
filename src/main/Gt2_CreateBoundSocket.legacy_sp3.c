#include <runtime/string.h>

typedef struct { unsigned char len; unsigned char family; unsigned short port; int address; } SockAddr;
typedef struct {
    void **items;
    int count;
    void (*extra)(void *);
    int (*a3)(void *, int);
    int (*a4)(void *, void *);
} Obj;
typedef struct { void **items; int count; } Self02054684;
typedef struct Q { int field0; unsigned short field4; } Q_02064d88;
typedef struct { Q_02064d88 *q; } T_02064d88;
typedef struct {
    int sock; int address; unsigned short port; unsigned short pad;
    Obj *list; void *array; char gap[0x10]; int param;
    char gap2[0x10]; int size1; int size2; int tail;
} State;
extern void *GsMem_Alloc(int size);
extern void GsMem_Free(void *block);
extern void DArray_FreeArray(void *p);
extern void *DArray_CreateArray(int elemSize, int count, void (*extra)(int *));
extern void GsHash_FreeTable(Self02054684 *self);
extern Obj *GsHash_CreateTable(int elemSize, int count, int capacity,
                          int (*a3)(T_02064d88 *, unsigned int), int (*a4)(int **, int **),
                          void (*extra)(void *));
extern int func_02054c30(int a, unsigned char *b, int *c);
extern int func_02054dfc(int sock, SockAddr *addr, unsigned char len);
extern int Gs_CloseSocket(int socket);
extern int Gs_OpenSocket(int domain, int type, int protocol);
extern void func_02055320(void);
extern void func_02064d48(int *p);
extern int func_02064d58(int **a0, int **a1);
extern int func_02064d88(T_02064d88 *p, unsigned int divisor);
extern int func_02064dfc(char *name, int *addr_out, unsigned short *port_out);
static inline void clear_address(int value, void *p) { int *q = p; q[0] = value; q[1] = value; }
int Gt2_CreateBoundSocket(State **out, char *name, int size1, int size2, int param) {
    State *s;
    unsigned short port;
    SockAddr addr;
    int address;
    int len;
    func_02055320();
    if (size2 == 0) size2 = 0x10000;
    if (size1 == 0) size1 = 0x10000;
    if (func_02064dfc(name, &address, &port) == 0) return 4;
    s = (State *)GsMem_Alloc(0x44);
    if (s == 0) return 1;
    memset(s, 0, 0x44);
    s->sock = -1;
    s->size2 = size2;
    s->size1 = size1;
    s->param = param;
    s->list = GsHash_CreateTable(4, 0x20, 2, func_02064d88, func_02064d58, 0);
    if (s->list == 0) { GsMem_Free(s); return 1; }
    s->array = DArray_CreateArray(4, 4, func_02064d48);
    if (s->array == 0) { GsHash_FreeTable((Self02054684 *)s->list); GsMem_Free(s); return 1; }
    s->sock = Gs_OpenSocket(2, 2, 0);
    if (s->sock == -1) { GsHash_FreeTable((Self02054684 *)s->list); DArray_FreeArray(s->array); GsMem_Free(s); return 3; }
    clear_address(0, &addr);
    addr.family = 2;
    addr.address = address;
    addr.port = ((port >> 8) & 0xff) | ((port << 8) & 0xff00);
    if (func_02054dfc(s->sock, &addr, 8) == -1) { Gs_CloseSocket(s->sock); GsHash_FreeTable((Self02054684 *)s->list); DArray_FreeArray(s->array); GsMem_Free(s); return 3; }
    len = 8;
    func_02054c30(s->sock, (unsigned char *)&addr, &len);
    s->address = addr.address;
    s->port = ((addr.port >> 8) & 0xff) | ((addr.port << 8) & 0xff00);
    *out = s;
    return 0;
}






