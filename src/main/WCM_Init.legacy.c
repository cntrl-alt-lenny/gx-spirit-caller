#include <nitro/os_irq.h>
#include <nitro/os_time.h>

extern void WcmInitOption(void);
extern void WCMi_InitCpsif(void);
extern unsigned int func_020931e8(void);
extern unsigned int OS_IsAlarmAvailable(void);
extern void OS_InitAlarm(void);
extern void OS_CreateAlarm(int *p);
extern char *gWcmWork;

int WCM_Init(void *buffer, unsigned int size) {
    int saved = OS_DisableIrq();

    if (gWcmWork != 0) {
        OS_RestoreIrq(saved);
        return 1;
    }
    if (buffer == 0) {
        OS_RestoreIrq(saved);
        return 1;
    }
    if ((unsigned int)buffer & 0x1f) {
        OS_RestoreIrq(saved);
        return 1;
    }
    if (size < 0x2300) {
        OS_RestoreIrq(saved);
        return 6;
    }
    gWcmWork = buffer;
    *(int *)(gWcmWork + 0x2260) = 1;
    *(unsigned short *)(gWcmWork + 0x2280) = 0;
    *(unsigned short *)(gWcmWork + 0x2268) = 0;
    *(unsigned char *)(gWcmWork + 0x226a) = 0;
    *(unsigned char *)(gWcmWork + 0x226b) = 0;
    *(unsigned short *)(gWcmWork + 0x2282) = 0;
    *(unsigned short *)(gWcmWork + 0x22f8) = 0;
    WcmInitOption();
    WCMi_InitCpsif();
    if (func_020931e8() == 0) {
        OS_InitTick();
    }
    if (OS_IsAlarmAvailable() == 0) {
        OS_InitAlarm();
    }
    OS_CreateAlarm((int *)(gWcmWork + 0x22cc));
    OS_RestoreIrq(saved);
    return 0;
}
