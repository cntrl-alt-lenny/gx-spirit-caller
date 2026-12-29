#include "../game/card_service.h"

extern int CARD_IsEnabled(void);
extern void OS_HaltForever(void);

void CARD_CheckEnabled(void) {
    int r = CARD_IsEnabled();

    if (r != 0) {
        return;
    }
    OS_HaltForever();
}
