#include "../game/dwc_backup_data.h"
#include "../game/pxi_callbacks.h"

/* Receives the other CPU's answers about the backup memory; 0xff stands for a FIFO error. */
void Callback_NVRAM(int tag, unsigned int data, int error) {
    gDwcBackupFifoResult = (unsigned short)(data & 0xff);
    gDwcBackupNvramDone = 1;
    if (error != 0) {
        gDwcBackupFifoResult = 0xff;
    }
    gDwcBackupFifoResult;   /* the original reads the code back and drops it */
}
