/* SOCLi_InitCommandPipe: result = arg0 + SOCLi_GetSizeCommandPipe(arg2); populates arg1
 * via OS_InitMessageQueue/OS_InitMutex, dispatches a timed worker via
 * OS_CreateThread (same 6-arg shape as func_02037918.c's established
 * signature) with a SOCLi_CommandPacketHandler callback, pokes OS_WakeupThreadDirect, and
 * returns the computed pointer.
 */
#include <nitro/os_sync.h>

typedef struct {
    unsigned short f0;
    unsigned char f2;
    unsigned char f3;
} Arg2Struct0206c110;

extern int SOCLi_GetSizeCommandPipe(unsigned char *settings);
extern void SOCLi_CommandPacketHandler(void *queue);

void *SOCLi_InitCommandPipe(void *buffer, void *pipe, Arg2Struct0206c110 *settings) {
    void *result;

    result = (char *)buffer + SOCLi_GetSizeCommandPipe((unsigned char *)settings);

    OS_InitMessageQueue(pipe, buffer, settings->f3);

    OS_InitMutex((char *)pipe + 0xe0);

    OS_CreateThread((char *)pipe + 0x20, SOCLi_CommandPacketHandler, pipe, result,
                  settings->f0, settings->f2);

    OS_WakeupThreadDirect((char *)pipe + 0x20);

    return result;
}
