/* func_02038c04: global check + helper + return 1.
 *
 *     push {r3, lr}
 *     ldr r0, [pool0]; ldr r0, [r0]
 *     cmp r0, #0; moveq r0, #0; popeq
 *     ldr r0, [pool1]; bl OS_UnlockMutex(&data2)
 *     mov r0, #1; pop
 *
 * data1: int at pool0; data2: array ptr at pool1.
 */
#include <nitro/os_sync.h>

extern int data_0219b248;
extern char data_0219b2a4[];

int func_02038c04(void) {
    if (data_0219b248 == 0) return 0;
    OS_UnlockMutex(data_0219b2a4);
    return 1;
}
