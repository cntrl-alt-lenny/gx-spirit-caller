extern unsigned short data_0210260c;
extern unsigned short data_02102610;
extern unsigned short data_02102614;
extern unsigned short data_02102618;

typedef struct Event Event;

extern int func_0209e7dc(void *arg);
extern void func_020a34e8(unsigned short cmd, int val);
extern int func_020a05bc(int a, int b, int c, int d, unsigned short e);
extern void func_020a4a78(Event *ev);

void func_020a52f0(void) {
    func_020a34e8(0x80, func_0209e7dc(func_020a4a78));
    func_020a34e8(0x1d, func_020a05bc((int)func_020a4a78, data_02102618, data_02102610, data_0210260c, data_02102614));
}
