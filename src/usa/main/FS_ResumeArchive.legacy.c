#include <nitro/os_irq.h>

extern int FSi_NextCommand(void *self);
extern void FSi_ExecuteAsyncCommand(int task);

typedef struct {
    char pad[0x1c];
    unsigned int flags;
} Device;

int FS_ResumeArchive(Device *self) {
    int task = 0;
    int irq = OS_DisableIrq();
    int locked = (self->flags & 8) ? 1 : 0;
    int unlocked = (locked == 0) ? 1 : 0;
    if (!unlocked) {
        self->flags &= ~8;
        task = FSi_NextCommand(self);
    }
    OS_RestoreIrq(irq);
    if (task != 0) {
        FSi_ExecuteAsyncCommand(task);
    }
    return unlocked;
}
