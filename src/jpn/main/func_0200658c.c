typedef struct {
    char pad[0x308];
    void (*callback)(void);
    int f30c, f310, f314;
    int (*poll)(void);
    int f31c, f320, f324, f328, f32c, f330, f334, f338, f33c, f340;
} State;
typedef struct { char pad[0x5a]; unsigned short keys; } Input;
extern State data_02103cc4[];
extern Input data_02104ac4;
extern int data_02104e6c[];
extern void func_02005688(void);
extern void func_02005f10(void);
extern void func_020071a8(void);
extern void func_0201d0fc(void);
extern void func_02031d44(void);
extern int func_0209a970(int);
extern void *func_020085b8(void);
extern int func_02034734(void);
extern void func_0209aa80(int,int,int);
extern void func_0208c858(void);
/* Assembly implementation leaves its status value in r0. */
extern unsigned int func_02092280(void);
extern void func_0201d3d4(void);
extern void func_0209372c(void);
extern void func_02091680(unsigned int);
extern void func_02093754(void *);
/* Original caller supplies no argument to this one-argument thunk. */
extern void func_0200a9d8();
extern int func_02022e90(int);
extern void func_020919a4(void *);
extern int func_0200c0c8(void);
extern int func_0200c2dc(void);
extern int func_02010aec(void);
extern int func_0200c578(void);
void func_0200658c(void) {
    int count, old, pending;
    for (;;) {
        func_02005688();
        func_02005f10();
        func_020071a8();
        func_0201d0fc();
        func_02031d44();
        if ((*(unsigned short *)0x027fffa8 & 0x8000) >> 15) {
            func_0209a970(0);
            if (func_020085b8() == 0 && func_02034734() == 0) {
                func_0209aa80(12,0,0);
                func_0208c858();
            }
        } else {
            func_0209a970(1);
        }
        if (data_02103cc4->callback) data_02103cc4->callback();
        if (func_02034734() == 0) {
            if ((data_02104ac4.keys & 0x30c) == 0x30c) {
                if (data_02103cc4->f320 && (func_02092280() & 0xf0000000) == 0x80000000) {
                    func_0201d3d4();
                    func_0209372c();
                    func_0209372c();
                    func_0209372c();
                    func_0209a970(0);
                    func_02091680(300);
                    func_02093754((void *)1);
                }
            } else data_02103cc4->f320 = 1;
        }
        func_0200a9d8();
        func_02022e90(1);
        func_020919a4(0);
        old = data_02104e6c[0];
        count = data_02103cc4->f334;
        data_02103cc4->f31c = 0;
        data_02103cc4->f338 = count - 1;
        data_02103cc4->f334 = 0;
        old += count;
        data_02103cc4->f340++;
        pending = data_02103cc4->f328;
        data_02104e6c[0] = old;
        if (pending) {
            while (func_0200c0c8() || func_0200c2dc()) {}
            data_02103cc4->f328 = 0;
        }
        if (data_02103cc4->f324) {
            while (func_02010aec() || func_0200c578() || func_02022e90(2) || func_02022e90(1)) {}
            data_02103cc4->f324 = 0;
        } else {
            while ((int)*(volatile unsigned short *)0x04000006 >= 191 && (int)*(volatile unsigned short *)0x04000006 < 208) {
                if (data_02103cc4->poll && data_02103cc4->poll()) break;
                if (!func_02010aec() && !func_0200c578() && !func_02022e90(2)) break;
            }
        }
    }
}
