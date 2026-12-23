typedef struct {
    char pad[0x54];
    unsigned short held;
} Pad;

extern Pad data_02104acc;
extern void func_02005688(void);
extern void func_02005f10(void);
extern unsigned int func_02006148(void);
extern void func_02020d30(int code);
extern void func_020919a4(void *queue);

/* Reports error 5, then waits for a touch or for button bit 0. */
int func_02020fc4(void) {
    func_02020d30(5);
    for (;;) {
        func_02005688();
        func_02005f10();
        if (func_02006148() != 0 || (data_02104acc.held & 1)) {
            break;
        }
        func_020919a4(0);
    }
    return 1;
}
