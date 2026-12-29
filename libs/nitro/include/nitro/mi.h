/* nitro/mi.h: copying and clearing memory.
 *
 * From our own matched code. Plain C types, because our files define u32 in two ways. `void *` is an
 * object whose type our files do not share yet. */
#ifndef NITRO_MI_H_
#define NITRO_MI_H_

#ifdef __cplusplus
extern "C" {
#endif

/* The CPU functions take the source or the value first, then the destination. Sizes are in bytes.
 * They move 16 bits, 32 bits or (Fast) 32 bytes at a time. */
void MIi_CpuClear16(int value, void *dst, unsigned int size);
void MIi_CpuCopy16(const void *src, void *dst, unsigned int size);
void Fill32(int value, void *dst, unsigned int size);
void Copy32(const void *src, void *dst, unsigned int size);
void MIi_CpuClearFast(int value, void *dst, unsigned int size);
void MIi_CpuCopyFast(const void *src, void *dst, unsigned int size);
/* The other way round: destination first. */
void MI_CpuFill8(void *dst, int value, unsigned int size);
void MI_WaitDma(int channel);
void MI_DmaCopy16(int channel, const void *src, void *dst, unsigned int size);
void MI_DmaCopy32(int channel, const void *src, void *dst, unsigned int size);
void MI_StopDma(int channel);
void MIi_CpuSend32(const void *src, void *port, unsigned int size);
void MI_Copy36B(const void *src, void *dst);
void MI_UncompressLZ8(const void *src, void *dst);

#ifdef __cplusplus
}
#endif

#endif
