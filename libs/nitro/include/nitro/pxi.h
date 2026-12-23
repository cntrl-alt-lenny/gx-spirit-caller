/* nitro/pxi.h: messages to the other CPU.
 *
 * From our own matched code. Plain C types, because our files define u32 in two ways. `void *` is an
 * object whose type our files do not share yet. */
#ifndef NITRO_PXI_H_
#define NITRO_PXI_H_

#ifdef __cplusplus
extern "C" {
#endif

void PXI_Init(void);
/* 0, or -1 when the hardware reports an error, or -2 when the queue is full. */
int PXI_SendWordByFifo(int tag, int data, int flag);
int PXI_IsCallbackReady(int tag, int processor);

#ifdef __cplusplus
}
#endif

#endif
