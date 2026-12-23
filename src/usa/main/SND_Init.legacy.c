#include <nitro/os_sync.h>

extern int data_021a6650;
extern int data_021a6654;
extern void SND_CommandInit(void);
extern void SND_AlarmInit(void);

void SND_Init(void) {
    if (data_021a6650 != 0) {
        return;
    }
    data_021a6650 = 1;
    OS_InitMutex(&data_021a6654);
    SND_CommandInit();
    SND_AlarmInit();
}
