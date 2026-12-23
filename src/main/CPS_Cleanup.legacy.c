/* CPS_Cleanup: tear down: run CPS_CalmDown, release the two lock objects
 * and clear the three state words. */
#include <nitro/os_sync.h>

extern char data_0219f0b8[];
extern char data_0219f178[];
extern int data_0219ef20;
extern int data_0219ef24;
extern volatile unsigned int data_0219ef28;
extern void CPS_CalmDown(void);
extern void OS_DestroyThread(void *p);
extern void reset_network_vars(int a);

void CPS_Cleanup(void) {
    CPS_CalmDown();
    OS_JoinThread(data_0219f0b8);
    OS_DestroyThread(data_0219f178);
    data_0219ef20 = 0;
    reset_network_vars(0);
    data_0219ef24 = 0;
    data_0219ef28 = 0;
}
