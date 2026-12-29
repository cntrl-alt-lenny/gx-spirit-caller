#include "../game/download_play.h"
#include "../game/download_images.h"
#include <nitro/os_irq.h>

extern int Mb_IsValidChildId(unsigned int x);
extern void MI_CpuCopyBytes(const void *src, void *dst, unsigned int size);

char *Mb_GetChildUserInfo(unsigned int x) {
    int saved = OS_DisableIrq();
    if (gMbWork && Mb_IsValidChildId(x)) {
        MI_CpuCopyBytes(&gMbWork->children[x - 1],
                      (char *)&gMbWork->askedPlayer, 0x16);
        OS_RestoreIrq(saved);
        return (char *)&gMbWork->askedPlayer;
    }
    OS_RestoreIrq(saved);
    return 0;
}
