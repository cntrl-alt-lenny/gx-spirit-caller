#include "../game/system_start.h"

extern unsigned int gOsPreviousExceptionHandler;
extern unsigned int gOsiExceptionUserHandler;
extern void OSi_ExceptionHandler(void);
struct HandlerArea {
    unsigned char padding[0xfdc];
    void (*handler)(void);
};

void OS_InitException(void) {
    struct HandlerArea *area = (struct HandlerArea *)0x027e3000;
    unsigned int handler = *(unsigned int *)0x027ffd9c;
    if (handler >= 0x02600000 && handler < 0x02800000) {
        gOsPreviousExceptionHandler = handler;
    } else {
        gOsPreviousExceptionHandler = 0;
    }
    if (gOsPreviousExceptionHandler == 0) {
        *(void (**)(void))0x027ffd9c = OSi_ExceptionHandler;
        area->handler = OSi_ExceptionHandler;
    }
    gOsiExceptionUserHandler = 0;
}
