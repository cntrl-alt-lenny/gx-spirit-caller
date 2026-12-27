#include <nitro/fs_inner.h>
#include <nitro/os_irq.h>
#include <nitro/os_sync.h>

typedef struct Context Context;
typedef struct Container {
    void *head;
    void *f04;
} Container;

typedef struct Obj Obj;
typedef Obj Node;
struct Obj {
    int pad0[2];
    Context *state;
    unsigned int flags;
    int type;
    int result;
    Container queue;
};
extern Node *FSi_NextCommand(Context *self);

static inline int is_async(Obj *obj) {
    if (obj->flags & 4) {
        return 1;
    } else {
        return 0;
    }
}

void FSi_ExecuteAsyncCommand(Obj *self) {
    Context *ctx = self->state;
    int irq;

    if (!self) {
        return;
    }
    do {
        irq = OS_DisableIrq();
        self->flags |= 0x40;
        if (is_async(self) != 0U) {
            OS_WakeupThread(&self->queue);
            OS_RestoreIrq(irq);
            return;
        }
        self->flags |= 8;
        OS_RestoreIrq(irq);
        if (FSi_TranslateCommand(self, self->type) == 6) {
            return;
        }
        self = FSi_NextCommand(ctx);
    } while (self);
}
