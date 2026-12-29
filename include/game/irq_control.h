#ifndef GAME_IRQ_CONTROL_H_
#define GAME_IRQ_CONTROL_H_

#include "game/irq_callback.h"

/* Control interrupts and dispatch timer and DMA callbacks. */

extern int Interrupts_DisableAll(void);
extern int OS_DisableInterrupts_IrqAndFiq(void);
extern void OS_EnableInterrupts(void);
extern int OS_GetCpsrIrq(void);
extern IrqCallback OS_GetIrqFunction(unsigned int mask);
extern void OS_InitIrqTable(void);
extern void OS_RestoreInterrupts_IrqAndFiq(int state);
extern void OS_WaitIrq(int clear, unsigned int mask);
extern void OSi_CommonCallback(int a, unsigned int b);
extern void OSi_IrqHandlerDma0(void);
extern void OSi_IrqHandlerDma1(void);
extern void OSi_IrqHandlerDma2(void);
extern void OSi_IrqHandlerDma3(void);
extern void OSi_IrqHandlerTimer0(void);
extern void OSi_IrqHandlerTimer1(void);
extern void OSi_IrqHandlerTimer2(void);
extern void OSi_IrqHandlerTimer3(void);
extern void OSi_SleepAlarmCallback(void *arg);

#endif /* GAME_IRQ_CONTROL_H_ */
