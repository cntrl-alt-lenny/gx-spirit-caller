/* game/irq_callback.h: the callbacks for DMA and timer interrupts, gOsiDmaTimerCallbacks.
 *
 * It is one table of 8 entries: 0 to 3 for DMA channels 0 to 3, 4 to 7 for timers 0 to 3. OSi_PostIrqEvent
 * takes one index for both kinds, and OS_SetIrqFunction fills both parts from the same base. The names are
 * descriptive guesses. */
#ifndef GAME_IRQ_CALLBACK_H_
#define GAME_IRQ_CALLBACK_H_

typedef void (*IrqCallback)(void *arg);

/* The initial handlers take no argument. OS_SetIrqFunction also accepts callbacks. */
typedef void (*DtcmIrqHandler)();
enum { IRQ_HANDLER_COUNT = 22 };
extern DtcmIrqHandler OSi_IrqCallbackTable[IRQ_HANDLER_COUNT];

typedef struct {
    IrqCallback callback;
    unsigned int enabled;           /* not 0: the interrupt stays switched on after the callback */
    void *arg;
} IrqCallbackInfo;                  /* 0xc bytes */

extern IrqCallbackInfo gOsiDmaTimerCallbacks[8];
extern unsigned short gOsiDmaTimerIrqBits[8];

/* The first 16 bytes of DTCM hold signed step index changes for the ADPCM decoder. */
extern unsigned char gDtcmStart[];

/* Pending interrupts for OS_WaitIrq, one bit each, near the end of DTCM. */
#define IRQ_CHECK_FLAGS (*(unsigned int *)((unsigned int)gDtcmStart + 0x3ff8))

extern void OSi_EnterTimerCallback(unsigned long timer, IrqCallback callback, void *arg);
extern void OSi_EnterDmaCallback(int channel, IrqCallback callback, void *arg);

#endif /* GAME_IRQ_CALLBACK_H_ */
