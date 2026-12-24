/* SOCLi_InitCommandPipe: result = arg0 + SOCLi_GetSizeCommandPipe(arg2); populates arg1
 * via OS_InitMessageQueue/OS_InitMutex, dispatches a timed worker via
 * OS_CreateThread (same 6-arg shape as func_02037968.c's established
 * signature) with a SOCLi_CommandPacketHandler callback, pokes OS_WakeupThreadDirect, and
 * returns the computed pointer.
 */

typedef struct {
    unsigned short f0;
    unsigned char f2;
    unsigned char f3;
} Arg2Struct0206c110;

extern int SOCLi_GetSizeCommandPipe(unsigned char *a0);
extern void OS_InitMessageQueue(void *p, int a1, int a2);
extern void OS_InitMutex(void *p);
extern void OS_CreateThread(void *obj, void (*cb)(void *queue), int z, int sum, int b, int c);
extern void OS_WakeupThreadDirect(void *p);
extern void SOCLi_CommandPacketHandler(void *queue);

void *SOCLi_InitCommandPipe(void *arg0, void *arg1, Arg2Struct0206c110 *arg2) {
    void *result;

    result = (char *)arg0 + SOCLi_GetSizeCommandPipe((unsigned char *)arg2);

    OS_InitMessageQueue(arg1, (int)arg0, arg2->f3);

    OS_InitMutex((char *)arg1 + 0xe0);

    OS_CreateThread((char *)arg1 + 0x20, SOCLi_CommandPacketHandler, (int)arg1, (int)result,
                  arg2->f0, arg2->f2);

    OS_WakeupThreadDirect((char *)arg1 + 0x20);

    return result;
}
