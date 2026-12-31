#include "../game/power.h"
#include "../game/power_state.h"
#include <nitro/os_irq.h>
#include <nitro/os_time.h>

#define REG_DISPCNT (*(volatile u32 *)0x04000000)
#define REG_IME (*(volatile u16 *)0x04000208)
#define REG_IF (*(volatile u32 *)0x04000214)
#define REG_DB_DISPCNT (*(volatile u32 *)0x04001000)

#define IRQ_ALL 0x3fffff
#define IRQ_IPC_RECEIVE 0x40000 /* a message from the other processor */
#define IRQ_CARD 0x100000       /* from the slot of the DS card */

#define DISPLAY_MODE_MASK 0x30000 /* of DISPCNT; the sub engine has only the lower bit */
#define DB_DISPLAY_MODE_MASK 0x10000

#define FRAME_COUNT (*(volatile u32 *)0x027ffc3c)
#define BOOT_SOURCE (*(u16 *)0x027ffc40)
#define BOOT_WITHOUT_CARD 2

/* Of `flags`. The two are taken out when there is no such card. */
#define SLEEP_FLAG_CARD 8
#define SLEEP_FLAG_CARTRIDGE 0x10
/* Added here: which lights were on, as PM_GetBackLight tells them. */
#define SLEEP_LIGHT_BIT3(on) ((on) << 5)
#define SLEEP_LIGHT_BIT2(on) ((on) << 6)

#define BOTH_SCREENS 2
#define LCD_WAIT_CYCLES 0x996a00

/* As in game/cartridge_slot.h, which has another u32 than the headers here. */
extern int Cartridge_CheckIdentity(void);
extern void OS_Halt(void); /* until the next interrupt */
extern void PMi_ExecuteList(PmCallback *n);

static inline u16 setInterruptMaster(u16 enabled) {
    u16 old = REG_IME;

    REG_IME = enabled;
    return old;
}

/* This and sendSleepStart are functions, because without them the compiler uses other registers. */
static inline u32 getFrameCount(void) {
    return FRAME_COUNT;
}

static inline void sendSleepStart(u16 flags, u16 value) {
    while (PMi_SendSleepStart(flags, value) != 0) { /* another request runs */
    }
}

/* Puts the console to sleep. When it wakes up, the display registers get their old values back; but
 * if SLEEP_FLAG_CARD is still set and the card's interrupt is pending, they stay as they are and
 * PM_ForceToPowerOff asks for the console to be switched off. That can fail when another request
 * runs; its result is not looked at. If it returns, the wake callbacks still run.
 * Exception allowed by the owner: `frame` is volatile, because the original writes it to the stack
 * and reads it back on every pass of the three loops that wait for the next frame. */
void PM_GoSleepMode(unsigned int flags, unsigned int valueA, unsigned int valueB) {
    int switchOff = 0;
    u32 dispcnt;
    u32 dbDispcnt;
    u16 sleepFlags;
    u16 ime;
    int enabled;
    u32 irqMask;
    int lcdPower;
    int light0, light1;
    volatile u32 frame;

    PMi_ExecuteList(gPmSleepCallbackList);

    ime = setInterruptMaster(0);
    enabled = OS_DisableIrq();
    irqMask = OS_DisableIrqMask(IRQ_ALL);
    OS_SetIrqMask(IRQ_IPC_RECEIVE);
    OS_RestoreIrq(enabled);
    setInterruptMaster(1);

    if ((flags & SLEEP_FLAG_CARD) && BOOT_SOURCE == BOOT_WITHOUT_CARD) {
        flags &= ~SLEEP_FLAG_CARD;
    }
    if ((flags & SLEEP_FLAG_CARTRIDGE) && !Cartridge_CheckIdentity()) {
        flags &= ~SLEEP_FLAG_CARTRIDGE;
    }

    dispcnt = REG_DISPCNT;
    dbDispcnt = REG_DB_DISPCNT;
    lcdPower = PM_GetLCDPower();
    /* The original does not check the result: after a failed read both lights stay unset. */
    PM_GetBackLight(&light0, &light1);
    Pm_SetBacklight(BOTH_SCREENS, 0);

    frame = getFrameCount();
    while (frame == getFrameCount()) {
    }
    frame = getFrameCount();
    REG_DISPCNT &= ~DISPLAY_MODE_MASK;
    REG_DB_DISPCNT &= ~DB_DISPLAY_MODE_MASK;
    while (frame == getFrameCount()) {
    }
    frame = getFrameCount();
    while (frame == getFrameCount()) {
    }

    sleepFlags = flags | SLEEP_LIGHT_BIT3(light0) | SLEEP_LIGHT_BIT2(light1);
    sendSleepStart(sleepFlags, valueA | valueB);
    OS_Halt();
    OS_SpinWait(LCD_WAIT_CYCLES);

    if ((flags & SLEEP_FLAG_CARD) && (REG_IF & IRQ_CARD)) {
        switchOff = 1;
    }
    if (!switchOff) {
        if (lcdPower == 1) {
            PMi_SetLCDPower(1, 1, 1, 0);
        } else {
            Pm_SetLed(1);
        }
        REG_DISPCNT = dispcnt;
        REG_DB_DISPCNT = dbDispcnt;
    }

    OS_DisableIrq();
    OS_SetIrqMask(irqMask);
    OS_RestoreIrq(enabled);
    setInterruptMaster(ime);

    if (switchOff) {
        PM_ForceToPowerOff();
    }
    PMi_ExecuteList(gPmWakeCallbackList);
}
