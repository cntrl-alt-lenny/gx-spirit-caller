/* game/irq_callback.h: the callbacks for DMA and timer interrupts, data_021a6354.
 *
 * It is one table of 8 entries: 0 to 3 for DMA channels 0 to 3, 4 to 7 for timers 0 to 3. OSi_PostIrqEvent
 * takes one index for both kinds, and func_020907b4 fills both parts from the same base. The names are
 * descriptive guesses. */
#ifndef GAME_IRQ_CALLBACK_H_
#define GAME_IRQ_CALLBACK_H_

typedef void (*IrqCallback)(void *arg);

typedef struct {
    IrqCallback callback;
    unsigned int enabled;           /* not 0: the interrupt stays switched on after the callback */
    void *arg;
} IrqCallbackInfo;                  /* 0xc bytes */

extern IrqCallbackInfo data_021a6354[8];

extern void func_02090690(unsigned long timer, IrqCallback callback, void *arg);
extern void func_020906dc(int channel, IrqCallback callback, void *arg);

#endif /* GAME_IRQ_CALLBACK_H_ */
