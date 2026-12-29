#include "../game/pxi_callbacks.h"

extern volatile unsigned short gDwcBackupFifoResult; /* the last answer's code; 0 is success */
extern int gDwcBackupNvramDone;            /* 1 once an answer has arrived */

/* Receives the other CPU's answers about the backup memory; 0xff stands for a FIFO error. */
void Callback_NVRAM(int tag, unsigned int data, int error) {
    gDwcBackupFifoResult = (unsigned short)(data & 0xff);
    gDwcBackupNvramDone = 1;
    if (error != 0) {
        gDwcBackupFifoResult = 0xff;
    }
    gDwcBackupFifoResult;   /* the original reads the code back and drops it */
}
