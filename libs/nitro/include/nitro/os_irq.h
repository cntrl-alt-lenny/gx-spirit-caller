/* nitro/os_irq.h: interrupts.
 *
 * From our own matched code. Plain C types, because our files define u32 in two ways. `void *` is an
 * object whose type our files do not share yet. */
#ifndef NITRO_OS_IRQ_H_
#define NITRO_OS_IRQ_H_

#ifdef __cplusplus
extern "C" {
#endif

/* Both return the IRQ bit of the CPU state from before the call, 0x80 when interrupts were off. */
int OS_DisableIrq(void);
int OS_RestoreIrq(int previous);
/* All return the mask from before the call. */
unsigned int OS_EnableIrqMask(unsigned int mask);
unsigned int OS_SetIrqMask(unsigned int mask);
/* The open parameter list is meant: a handler for DMA or a timer gets a `void *`, the others get nothing. */
void OS_SetIrqFunction(unsigned int mask, void (*handler)());
void OSi_PostIrqEvent(int slot);
unsigned int OS_DisableIrqMask(unsigned int mask);
unsigned int OS_ResetRequestIrqMask(unsigned int mask);

#ifdef __cplusplus
}
#endif

#endif
