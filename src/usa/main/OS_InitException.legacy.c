extern unsigned int data_021a6558;
extern unsigned int data_021a6550;
extern void OSi_ExceptionHandler(void);
struct HandlerArea {
    unsigned char padding[0xfdc];
    void (*handler)(void);
};
void OS_InitException(void) {
    struct HandlerArea *area = (struct HandlerArea *)0x027e3000;
    unsigned int handler = *(unsigned int *)0x027ffd9c;
    if (handler >= 0x02600000 && handler < 0x02800000) {
        data_021a6558 = handler;
    } else {
        data_021a6558 = 0;
    }
    if (data_021a6558 == 0) {
        *(void (**)(void))0x027ffd9c = OSi_ExceptionHandler;
        area->handler = OSi_ExceptionHandler;
    }
    data_021a6550 = 0;
}


