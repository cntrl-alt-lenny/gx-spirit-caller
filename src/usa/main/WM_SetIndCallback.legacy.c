#include <nitro/os_irq.h>

typedef struct {
    char    _pad[0xc8];
    void   *field_c8;            /* +0xc8 */
} obj_0209e8d0_t;

extern int WMi_CheckInitialized(void);
extern obj_0209e8d0_t *WMi_GetSystemWork(void);

int WM_SetIndCallback(void *callback) {
    int saved = OS_DisableIrq();
    int r = WMi_CheckInitialized();
    if (r != 0) {
        OS_RestoreIrq(saved);
        return r;
    }
    WMi_GetSystemWork()->field_c8 = callback;
    OS_RestoreIrq(saved);
    return 0;
}
