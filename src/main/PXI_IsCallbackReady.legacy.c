/* PXI_IsCallbackReady: has this processor (0: ARM9, 1: ARM7) set a function for the messages with this
 * tag? Both note it in the memory they share. */
typedef struct {
    char pad0[0x388];
    unsigned int ready[2];
} SharedWork;

int PXI_IsCallbackReady(int tag, int processor) {
    SharedWork *work = (SharedWork *)0x027ffc00;

    return (work->ready[processor] & (1 << tag)) ? 1 : 0;
}
