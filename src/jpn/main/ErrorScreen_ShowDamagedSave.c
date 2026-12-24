#include <nitro/os_sync.h>

typedef struct {
    char pad[0x54];
    unsigned short held;
} Pad;

extern Pad gKeys;
extern void Keys_Update(void);
extern void Touch_Update(void);
extern unsigned int Touch_IsPressed(void);
extern void ErrorScreen_Show(int code);

/* Reports error 5, then waits for a touch or for button bit 0. */
int ErrorScreen_ShowDamagedSave(void) {
    ErrorScreen_Show(5);
    for (;;) {
        Keys_Update();
        Touch_Update();
        if (Touch_IsPressed() != 0 || (gKeys.held & 1)) {
            break;
        }
        OS_SleepThread(0);
    }
    return 1;
}
