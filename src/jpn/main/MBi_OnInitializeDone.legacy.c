extern unsigned short data_0210260c;
extern unsigned short data_02102610;
extern unsigned short data_02102614;
extern unsigned short data_02102618;

typedef struct Event Event;
extern int WM_SetIndCallback(void *callback);
extern void func_020a34e8(unsigned short cmd, int val);
extern int WM_SetLifeTime(int callback, int b, int c, int d, unsigned short e);
extern void func_020a4a78(Event *ev);

void MBi_OnInitializeDone(void) {
    func_020a34e8(0x80, WM_SetIndCallback(func_020a4a78));
    func_020a34e8(0x1d, WM_SetLifeTime((int)func_020a4a78, data_02102618, data_02102610,
        data_0210260c, data_02102614));
}
