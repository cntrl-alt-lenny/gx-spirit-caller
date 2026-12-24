extern struct { unsigned short f0; char pad[0x80a]; int f80c; int f810; } data_ov002_022ce950;
extern struct { char pad[0xcf8]; int fcf8; } data_ov002_022d016c;
extern void func_ov002_021b29c0(void);
extern void func_ov002_021b2ab4(void);
extern int func_ov002_0229ade0(int a, int b, int c, int d);
extern int Ov002_IsScreenCommandBusy(int arg);

void Ov002_EnterPhase(int arg)
{
    int flag = (data_ov002_022ce950.f0 & 0x8000) != 0;
    if (data_ov002_022ce950.f810 == 0) {
        func_ov002_0229ade0(4, flag, arg, 0);
        data_ov002_022d016c.fcf8 = arg;
        func_ov002_021b29c0();
        func_ov002_021b2ab4();
        data_ov002_022ce950.f810++;
        return;
    }
    if (Ov002_IsScreenCommandBusy(4) != 0)
        return;
    func_ov002_0229ade0(0x24, 0, 0, 0);
    data_ov002_022ce950.f80c = 0;
}
