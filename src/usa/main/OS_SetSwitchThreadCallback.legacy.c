#include <nitro/os_irq.h>

#include <nitro/os_thread.h>

extern OSThreadInfo gOsThreadInfo;

int OS_SetSwitchThreadCallback(int callback) {
    int saved = OS_DisableIrq();
    int previous = (int)gOsThreadInfo.onSwitch;
    gOsThreadInfo.onSwitch = (void (*)(OSThread *, OSThread *))callback;
    OS_RestoreIrq(saved);
    return previous;
}
