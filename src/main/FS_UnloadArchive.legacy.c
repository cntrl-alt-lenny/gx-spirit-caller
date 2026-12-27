#include <nitro/fs_inner.h>
#include <nitro/os_irq.h>

typedef struct Dev Dev;
typedef struct Node {
    struct Node *prev;
    struct Node *next;
} Node;
struct Dev {
    char pad[0x1c];
    volatile unsigned int flags;
    int f20;
    Node *head;
    int f28, f2c, f30, f34, f38, f3c;
    volatile int f40;
};
extern int FS_SuspendArchive(Dev *dev);
extern int FS_ResumeArchive(Dev *self);

static inline int acquire(Dev *dev, unsigned int flags) {
    return FS_SuspendArchive(dev);
}

int FS_UnloadArchive(Dev *dev) {
    int irq = OS_DisableIrq();
    int active = (dev->flags & 2) ? 1 : 0;

    if (active != 0) {
        int acquired = acquire(dev, dev->flags);
        Node *node;

        dev->flags |= 0x80;
        node = dev->head;
        while (node != 0) {
            Node *next = node->next;

            FSi_ReleaseCommand(node, 3);
            node = next;
        }
        dev->head = 0;
        if (acquired != 0) {
            FS_ResumeArchive(dev);
        }
        dev->f28 = 0;
        dev->f2c = 0;
        dev->f30 = 0;
        dev->f34 = 0;
        dev->f38 = 0;
        dev->f40 = 0;
        dev->f3c = dev->f40;
        dev->flags &= ~0xa2;
    }
    OS_RestoreIrq(irq);
    return 1;
}
