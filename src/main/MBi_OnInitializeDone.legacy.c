extern unsigned short data_021026ec;
extern unsigned short data_021026f0;
extern unsigned short data_021026f4;
extern unsigned short data_021026f8;

typedef struct Event Event;
extern int WM_SetIndCallback(void *callback);
extern void func_020a35dc(unsigned short cmd, int val);
extern int WM_SetLifeTime(int callback, int b, int c, int d, unsigned short e);
extern void func_020a4b6c(Event *ev);

void MBi_OnInitializeDone(void) {
    func_020a35dc(0x80, WM_SetIndCallback(func_020a4b6c));
    func_020a35dc(0x1d, WM_SetLifeTime((int)func_020a4b6c, data_021026f8, data_021026f0,
        data_021026ec, data_021026f4));
}
