#include "../game/download_images.h"
#include <nitro/os_irq.h>

extern char *gMbWork;
extern int Mb_IsValidChildId(unsigned int x);
extern void MI_CpuCopyBytes(const void *src, void *dst, unsigned int size);

char *Mb_GetChildUserInfo(unsigned int x) {
    int saved = OS_DisableIrq();
    if (gMbWork && Mb_IsValidChildId(x)) {
        MI_CpuCopyBytes(gMbWork + 0x1340 + (x - 1) * 0x16,
                      gMbWork + 0x1772, 0x16);
        OS_RestoreIrq(saved);
        return gMbWork + 0x1772;
    }
    OS_RestoreIrq(saved);
    return 0;
}
