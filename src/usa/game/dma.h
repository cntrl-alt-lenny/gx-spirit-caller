/* game/dma.h: the DMA registers, and the sending of commands to the 3D engine by DMA.
 *
 * The registers and their bits are public knowledge, the member names are ours. Plain C types only,
 * because our files define u32 in two ways. */
#ifndef GAME_DMA_H_
#define GAME_DMA_H_

#include "game/types.h"

#include "../game/irq_callback.h"

/* The control word of a channel. The low bits are the number of units. */
#define DMA_ENABLE 0x80000000
#define DMA_IRQ 0x40000000           /* an interrupt at the end */
#define DMA_START_MASK 0x38000000    /* what starts the copy; 0: at once */
#define DMA_START_GX_FIFO 0x38000000 /* whenever the 3D engine has room */
#define DMA_32BIT 0x04000000         /* the units are words, else halfwords */
#define DMA_REPEAT 0x02000000
#define DMA_SOURCE_FIXED 0x01000000
#define DMA_DEST_FIXED 0x00400000

/* For MIi_CheckDma0SourceAddress: the source address goes up. */
#define DMA_SOURCE_UP 0

/* One word for each channel, the source when memory is filled. */
#define DMA_FILL_ADDRESS(channel) (0x040000e0 + (channel) * 4)

#define GX_FIFO_ADDRESS 0x04000400
#define REG_GXSTAT (*(volatile unsigned int *)0x04000600)
#define GXSTAT_FIFO_UNDER_HALF 0x02000000
#define GXSTAT_IRQ_MASK 0xc0000000u     /* when the 3D engine interrupts */
#define GXSTAT_IRQ_UNDER_HALF 0x40000000
#define IRQ_GX_FIFO 0x200000

/* What MI_SendGXCommandAsync and MI_SendGXCommandAsyncFast have in progress. */
typedef struct {
    int busy;
    int channel;               /* 0x04 */
    int source;                /* 0x08: of the part that comes next */
    unsigned int remaining;    /* 0x0c: bytes */
    IrqCallback callback;      /* 0x10: called at the end, NULL for none */
    void *arg;                 /* 0x14 */
    unsigned int savedIrqMode; /* 0x18: the two bits of GXSTAT_IRQ_MASK, put back at the end */
    IrqCallback savedHandler;  /* 0x1c: of IRQ_GX_FIFO, put back at the end */
} GxCommandState;              /* 0x20 bytes */

extern GxCommandState gMiGxCommandState;

extern void MIi_CheckDma0SourceAddress(unsigned long channel, unsigned long source,
    unsigned long size, unsigned long direction);
extern void MIi_DmaSetParams(int ch, int sad, int dad, int ctrl);
extern void MIi_DmaSetParams_noInt(int ch, int sad, int dad, int ctrl);

extern void MI_DmaFill32(u32 dmaNo, void *src, u32 value, u32 size);
extern void MI_DmaFill32Async(int channel, void *destination, unsigned int value,
    unsigned int size, IrqCallback callback, void *arg);
extern void MI_SendGXCommandAsync(int channel, void *src, int size, IrqCallback callback,
    void *arg);
extern void MI_SendGXCommandAsyncFast(int channel, void *source, unsigned int size,
    IrqCallback callback, void *arg);
extern void MIi_CheckAnotherAutoDMA(int channel, unsigned int mode);
extern void MIi_DmaSetParams_wait_noInt(u32 dmaNo, u32 src, void *dest, u32 ctrl);

#endif /* GAME_DMA_H_ */
