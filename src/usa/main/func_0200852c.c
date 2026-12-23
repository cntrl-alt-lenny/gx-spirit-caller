/* func_0200852c: 7-call sequence with conditional 50-iter loop + final field set. */

extern void func_02007f3c(void);
extern void func_02034a18(void);
extern int  func_0200857c(void);
extern void func_02008aac(void);
extern void func_02009610(void);
extern int  func_02009230(int i);

typedef struct {
    char _pad0[0xc];
    int  f_c;
} state_02104f3c_t;
extern state_02104f3c_t data_02104e5c;

int func_0200852c(void) {
    func_02007f3c();
    func_02034a18();
    if (func_0200857c()) {
        int i;
        func_02008aac();
        func_02009610();
        for (i = 0; i < 0x32; i++) {
            func_02009230(i);
        }
    }
    data_02104e5c.f_c = -1;
    return 1;
}
