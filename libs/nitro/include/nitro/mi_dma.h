/* nitro/mi_dma.h: copying in the background.
 *
 * From our own matched code. Plain C types, because our files define u32 in two ways. `void *` is an
 * object whose type our files do not share yet. */
#ifndef NITRO_MI_DMA_H_
#define NITRO_MI_DMA_H_

#ifdef __cplusplus
extern "C" {
#endif

/* `callback` gets `arg` when the copy has ended; without one the function returns at once. */
void MI_DmaCopy32Async(int channel, const void *src, void *dst, unsigned int size, void (*callback)(void *arg), void *arg);

#ifdef __cplusplus
}
#endif

#endif
