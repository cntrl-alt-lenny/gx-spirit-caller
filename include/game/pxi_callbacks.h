#ifndef GAME_PXI_CALLBACKS_H_
#define GAME_PXI_CALLBACKS_H_

extern void (*gPxiFifoCallbacks[32])(int, unsigned int, int);

extern void Callback_NVRAM(int tag, unsigned int data, int error);
extern int DwcBackup_FinishWrite(void);
extern int DwcBackup_ReadBytes(unsigned int source, unsigned int size, void *dst);
extern void DwcBackup_WriteBytes(unsigned int destination, unsigned int length, void *source);
extern void InitPXI(void);
extern void PXI_InitFifo(void);
extern void PXI_SetFifoRecvCallback(int slot, void (*value)(int, unsigned int, int));
extern void PXIi_HandlerRecvFifoNotEmpty(void);
extern void PxiFifoCallback(int slot, unsigned int data, int error);

typedef union {
    unsigned int raw;
    struct {
        unsigned int tag : 5;
        unsigned int error : 1;
        unsigned int data : 26;
    } bits;
} PxiWord;

#endif
