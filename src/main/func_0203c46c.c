#include <nitro/os_thread.h>
#include <nitro/os_irq.h>
#include <nitro/os_sync.h>
#include <nnsys/fnd.h>

typedef struct { char pad[0xae]; unsigned char a,b; } state_0203baa0_t;
typedef struct { char pad[0x78]; void *a,*b,*c,*d; } FreeObj;
struct F02088518 { char pad[68]; int f44,f48; };
typedef struct { int f_0; char pad[6]; unsigned short h_a; } state_0_a_t;
typedef struct { void *head,*tail; unsigned short count,offset; } List;
typedef struct { int *owner; int body[43]; unsigned short flags; } Obj;
extern void func_0203baa0(state_0203baa0_t *);
extern void func_0203bbac(FreeObj *);
/* The original caller forwards three arguments; the C wrapper uses only p. */
extern int func_0203c638();
extern void NNS_SndStrmStop(int *);
extern void NNS_SndStrmFreeChannel(struct F02088518 *);
extern int data_0219b328;
extern char data_0219b384[],data_0219b36c[];
extern List data_0219d070,data_0219d07c;
void func_0203c46c(Obj *p, int arg) {
    int irq;
    char *node;
    if (!p) return;
    if (arg) {
        p->flags |= 0x1000;
        func_0203c638((char *)p,0,arg);
        return;
    }
    data_0219b328 = 1;
    OS_LockMutex(data_0219b384);
    OS_LockMutex(data_0219b36c);
    p->flags |= 1;
    NNS_SndStrmStop(p->body);
    if (!(p->flags & 0x2000)) {
        NNS_SndStrmFreeChannel((struct F02088518 *)p->body);
        func_0203baa0((state_0203baa0_t *)p);
    }
    irq = OS_DisableIrq();
    node = 0;
    for (;;) {
        node = (char *)NNS_FndGetNextListObject((state_0_a_t *)&data_0219d070,node);
        if (!node) break;
        if (*(Obj **)(node+8) == p) {
            NNS_FndRemoveListObject(&data_0219d070,node);
            NNS_FndAppendListObject((char *)&data_0219d07c,node);
        }
    }
    OS_RestoreIrq(irq);
    func_0203bbac((FreeObj *)p);
    p->flags = 0;
    *p->owner = 0;
    OS_UnlockMutex((OSMutex *)data_0219b36c);
    OS_UnlockMutex((OSMutex *)data_0219b384);
    data_0219b328 = 0;
}

