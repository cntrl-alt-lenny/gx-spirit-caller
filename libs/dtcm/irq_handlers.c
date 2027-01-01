#include "game/irq_callback.h"
#include "game/irq_wait.h"

extern void OS_DefaultIrqHandler(void);
extern void OSi_IrqHandlerTimer0(void);
extern void OSi_IrqHandlerTimer1(void);
extern void OSi_IrqHandlerTimer2(void);
extern void OSi_IrqHandlerTimer3(void);
extern void OSi_IrqHandlerDma0(void);
extern void OSi_IrqHandlerDma1(void);
extern void OSi_IrqHandlerDma2(void);
extern void OSi_IrqHandlerDma3(void);

/* DMA and timer slots dispatch through gOsiDmaTimerCallbacks. */
DtcmIrqHandler OSi_IrqCallbackTable[IRQ_HANDLER_COUNT] = {
    OS_DefaultIrqHandler,
    OS_DefaultIrqHandler,
    OS_DefaultIrqHandler,
    OSi_IrqHandlerTimer0,
    OSi_IrqHandlerTimer1,
    OSi_IrqHandlerTimer2,
    OSi_IrqHandlerTimer3,
    OS_DefaultIrqHandler,
    OSi_IrqHandlerDma0,
    OSi_IrqHandlerDma1,
    OSi_IrqHandlerDma2,
    OSi_IrqHandlerDma3,
    OS_DefaultIrqHandler,
    OS_DefaultIrqHandler,
    OS_DefaultIrqHandler,
    OS_DefaultIrqHandler,
    OS_DefaultIrqHandler,
    OS_DefaultIrqHandler,
    OS_DefaultIrqHandler,
    OS_DefaultIrqHandler,
    OS_DefaultIrqHandler,
    OS_DefaultIrqHandler,
};

/* The threads that wait for an interrupt. */
OSThreadQueue OSi_IrqCheckBuf;
