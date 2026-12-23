#include <nitro/os_irq.h>

extern int data_021a8320;
extern int data_021a8334;
extern int FS_SuspendArchive(int *p);
extern void FS_ResumeArchive(int *p);

int FS_SetDefaultDMA(int newval) {
    int saved = OS_DisableIrq();
    int old = data_021a8320;
    int result = FS_SuspendArchive(&data_021a8334);
    data_021a8320 = newval;
    if (result != 0) {
        FS_ResumeArchive(&data_021a8334);
    }
    OS_RestoreIrq(saved);
    return old;
}
