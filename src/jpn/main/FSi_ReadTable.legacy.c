/* Mark the table read as pending before invoking the archive callback. */
#include <nitro/os_irq.h>
#include <nitro/os_sync.h>

int FSi_ReadTable(void *param0, int param1, int param2) {
    void *dev = *(void **)param0;
    int result;

    *(int *)((char *)dev + 0x1c) |= 0x200;

    {
        int (*fn)(void *, int, int, int) = *(void **)((char *)dev + 0x50);
        result = fn(dev, param1, *(int *)((char *)param0 + 0x4), param2);
    }

    switch (result) {
    case 0:
    case 1:
        *(int *)((char *)dev + 0x1c) &= ~0x200;
        break;

    case 6: {
        int irq_state = OS_DisableIrq();

        if ((*(int *)((char *)dev + 0x1c) & 0x200) != 0) {
            do {
                OS_SleepThread((char *)dev + 0xc);
            } while ((*(int *)((char *)dev + 0x1c) & 0x200) != 0);
        }

        OS_RestoreIrq(irq_state);
        result = *(int *)((char *)(*(void **)((char *)dev + 0x24)) + 0x14);
        break;
    }
    }

    *(int *)((char *)param0 + 0x4) += param2;

    return result;
}
