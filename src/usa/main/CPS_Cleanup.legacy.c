/* CPS_Cleanup: tear down: run CPS_CalmDown, release the two lock objects
 * and clear the three state words. */
#include <nitro/os_sync.h>

extern char data_0219efd8[];
extern char data_0219f098[];
extern int data_0219ee40;
extern int data_0219ee44;
extern volatile unsigned int data_0219ee48;
extern void CPS_CalmDown(void);
extern void OS_DestroyThread(void *p);
extern void reset_network_vars(int a);

void CPS_Cleanup(void) {
    CPS_CalmDown();
    OS_JoinThread(data_0219efd8);
    OS_DestroyThread(data_0219f098);
    data_0219ee40 = 0;
    reset_network_vars(0);
    data_0219ee44 = 0;
    data_0219ee48 = 0;
}
