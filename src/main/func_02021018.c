typedef struct {
    char pad[0x54];
    unsigned short held;
} Pad;

extern Pad data_02104bac;
extern void func_020056a4(void);
extern void func_02005f2c(void);
extern unsigned int func_02006164(void);
extern void func_02020d84(int code);
extern void func_02091a8c(void *queue);

/* Reports error 5, then waits for a touch or for button bit 0. */
int func_02021018(void) {
    func_02020d84(5);
    for (;;) {
        func_020056a4();
        func_02005f2c();
        if (func_02006164() != 0 || (data_02104bac.held & 1)) {
            break;
        }
        func_02091a8c(0);
    }
    return 1;
}
