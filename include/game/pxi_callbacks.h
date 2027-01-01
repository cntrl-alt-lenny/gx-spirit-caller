#ifndef GAME_PXI_CALLBACKS_H_
#define GAME_PXI_CALLBACKS_H_

/* The channels to the other processor: the `tag` of the PXI_ functions, an index into
 * gPxiFifoCallbacks. Each is named after the code that uses it. */
enum {
    PXI_TAG_NVRAM = 4,      /* the backup memory in the console, with the Wi-Fi settings */
    PXI_TAG_CLOCK = 5,
    PXI_TAG_TOUCH = 6,
    PXI_TAG_SOUND = 7,
    PXI_TAG_POWER = 8,
    PXI_TAG_WIRELESS = 10,
    PXI_TAG_CARD = 11,
    PXI_TAG_RESET = 12,
    PXI_TAG_CARTRIDGE = 13,
    PXI_TAG_CARD_PULLED_OUT = 14,
    PXI_TAG_CARTRIDGE_PHI = 17
};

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
