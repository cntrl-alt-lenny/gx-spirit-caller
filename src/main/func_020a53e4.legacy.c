extern unsigned short data_021026ec;
extern unsigned short data_021026f0;
extern unsigned short data_021026f4;
extern unsigned short data_021026f8;

typedef struct Event Event;

extern void *func_0209e8d0(void *arg);
extern void func_020a35dc(unsigned short cmd, int val);
extern int func_020a06b0(int a, int b, int c, int d, unsigned short e);
extern void func_020a4b6c(Event *ev);

void func_020a53e4(void) {
    func_020a35dc(0x80, (int)func_0209e8d0(func_020a4b6c));
    func_020a35dc(0x1d, func_020a06b0((int)func_020a4b6c, data_021026f8, data_021026f0, data_021026ec, data_021026f4));
}
