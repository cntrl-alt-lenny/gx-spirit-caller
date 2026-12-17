typedef struct {
    char pad[0x308];
    void (*callback)(void);
    int f30c, f310, f314;
    int (*poll)(void);
    int f31c, f320, f324, f328, f32c, f330, f334, f338, f33c, f340;
} State;
typedef struct { char pad[0x5a]; unsigned short keys; } Input;
extern State data_02103da4[];
extern Input data_02104ba4;
extern int data_02104f4c[];
extern void func_020056a4(void);
extern void func_02005f2c(void);
extern void func_020071c4(void);
extern void func_0201d150(void);
extern void func_02031d98(void);
extern int func_0209aa64(int);
extern void *func_020085d4(void);
extern int func_02034784(void);
extern void func_0209ab74(int,int,int);
extern void func_0208c940(void);
/* Assembly implementation leaves its status value in r0. */
extern unsigned int func_02092368(void);
extern void func_0201d428(void);
extern void func_02093820(void);
extern void func_02091768(unsigned int);
extern void func_02093848(void *);
/* Original caller supplies no argument to this one-argument thunk. */
extern void func_0200a9f4();
extern int func_02022ee4(int);
extern void func_02091a8c(void *);
extern int func_0200c0e4(void);
extern int func_0200c2f8(void);
extern int func_02010b08(void);
extern int func_0200c594(void);
void func_020065a8(void) {
    int count, old, pending;
    for (;;) {
        func_020056a4();
        func_02005f2c();
        func_020071c4();
        func_0201d150();
        func_02031d98();
        if ((*(unsigned short *)0x027fffa8 & 0x8000) >> 15) {
            func_0209aa64(0);
            if (func_020085d4() == 0 && func_02034784() == 0) {
                func_0209ab74(12,0,0);
                func_0208c940();
            }
        } else {
            func_0209aa64(1);
        }
        if (data_02103da4->callback) data_02103da4->callback();
        if (func_02034784() == 0) {
            if ((data_02104ba4.keys & 0x30c) == 0x30c) {
                if (data_02103da4->f320 && (func_02092368() & 0xf0000000) == 0x80000000) {
                    func_0201d428();
                    func_02093820();
                    func_02093820();
                    func_02093820();
                    func_0209aa64(0);
                    func_02091768(300);
                    func_02093848((void *)1);
                }
            } else data_02103da4->f320 = 1;
        }
        func_0200a9f4();
        func_02022ee4(1);
        func_02091a8c(0);
        old = data_02104f4c[0];
        count = data_02103da4->f334;
        data_02103da4->f31c = 0;
        data_02103da4->f338 = count - 1;
        data_02103da4->f334 = 0;
        old += count;
        data_02103da4->f340++;
        pending = data_02103da4->f328;
        data_02104f4c[0] = old;
        if (pending) {
            while (func_0200c0e4() || func_0200c2f8()) {}
            data_02103da4->f328 = 0;
        }
        if (data_02103da4->f324) {
            while (func_02010b08() || func_0200c594() || func_02022ee4(2) || func_02022ee4(1)) {}
            data_02103da4->f324 = 0;
        } else {
            while ((int)*(volatile unsigned short *)0x04000006 >= 191 && (int)*(volatile unsigned short *)0x04000006 < 208) {
                if (data_02103da4->poll && data_02103da4->poll()) break;
                if (!func_02010b08() && !func_0200c594() && !func_02022ee4(2)) break;
            }
        }
    }
}
