#include "ov004_wifi.h"
#include <nitro/gx.h>
#include <nitro/rtc.h>

#define BACKUP_WORK_SIZE 0x700

extern void GX_DispOff(void);
extern u32 func_02093100(void);     /* checks the tick timer */
extern u32 OS_IsAlarmAvailable(void);
extern void func_0208c758();        /* sets up the displays */
extern void FS_Init(u32 defaultDma);
extern void TP_Init(void);
extern int DWC_BM_Init(void *work);

/* Checks the libraries, keeps what the game had and starts all parts. */
void Ov004_InitSystem(void) {
    void *work;
    u16 ime = REG_IME;

    REG_IME = 0;
    GX_DispOff();
    REG_DB_DISPCNT &= ~DISPLAY_ON;
    if (!func_02093100()) {
        func_02093b08();
    }
    if (!OS_IsAlarmAvailable()) {
        func_02093b08();
    }
    GX_VBlankIntr(FALSE);
    func_0208c758();
    FS_Init(-1);
    TP_Init();
    RTC_Init();
    GX_DispOff();
    REG_DB_DISPCNT &= ~DISPLAY_ON;
    Ov004_SaveVideoBanks();
    Ov004_CreateHeap((void *)gOv004_HeapMemory);
    Ov004_InitInterrupts();
    Ov004_InitTasks();
    Ov004_OpenArchive();
    Ov004_InitInput();
    Ov004_InitFades();
    work = Ov004_AllocMemory(BACKUP_WORK_SIZE, 0x20);
    DWC_BM_Init(work);
    Ov004_FreeAndClear(&work);
}
