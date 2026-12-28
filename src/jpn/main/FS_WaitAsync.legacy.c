#include <nitro/os_irq.h>
#include <nitro/os_sync.h>

#include "../game/file_system.h"

extern int FSi_ExecuteSyncCommand(FsFile *self);

int FS_WaitAsync(FsFile *dev) {
    int irq;
    int acquired = 0;
    irq = OS_DisableIrq();
    if ((dev->flags & 1) ? 1 : 0) {
        acquired = (dev->flags & 0x44) ? 0 : 1;
        if (acquired) {
            dev->flags |= 4;
            do {
                OS_SleepThread(&dev->queue);
            } while (!(dev->flags & 0x40));
        } else {
            do {
                OS_SleepThread(&dev->queue);
            } while ((dev->flags & 1) ? 1 : 0);
        }
    }
    OS_RestoreIrq(irq);
    if (acquired) {
        return FSi_ExecuteSyncCommand(dev);
    }
    return dev->result == 0 ? 1 : 0;
}
