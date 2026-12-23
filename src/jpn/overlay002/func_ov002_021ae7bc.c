typedef struct { int f0, f4, f8, fc, f10; } Config;
typedef struct { char pad0[0xce4]; int fce4; int fce8; int fcec; int fcf0; int fcf4; char pad1[0x14]; int fd0c; } State;
typedef struct { int life; char pad[0x864]; } Player;
extern Player data_ov002_022cf08c[];
extern char data_ov002_022cd670[], data_ov002_022cd778[];
extern Config data_ov002_022cd65c;
extern State data_ov002_022d008c;
extern int data_ov002_022cd664[];
extern void func_ov002_021ae6d8(void);
extern void func_ov002_021ba754(int side, void *deck);
extern void func_ov002_021ba150(int side);
extern int func_ov002_0229acd0(int command, ...);
extern void func_ov002_021b077c(int a);
extern void func_ov002_021d46ac(unsigned short a0, unsigned short a1, unsigned short a2, unsigned short a3);
int func_ov002_021ae7bc(void) {
    func_ov002_021ae6d8();
    data_ov002_022cf08c[0].life = 8000;
    data_ov002_022cf08c[1].life = 8000;
    func_ov002_021ba754(0, data_ov002_022cd670);
    func_ov002_021ba754(1, data_ov002_022cd778);
    data_ov002_022d008c.fce4 = data_ov002_022cd65c.f0;
    func_ov002_021ba150(data_ov002_022cd65c.f10);
    func_ov002_021ba150(1 - data_ov002_022cd65c.f10);
    func_ov002_0229acd0(13, 0, data_ov002_022cf08c[0].life, 0);
    func_ov002_0229acd0(13, 1, data_ov002_022cf08c[1].life, 0);
    func_ov002_0229acd0(20, 0, 13, 0);
    func_ov002_0229acd0(20, 1, 13, 0);
    func_ov002_0229acd0(20, 0, 12, 0);
    func_ov002_0229acd0(20, 1, 12, 0);
    data_ov002_022d008c.fcec = data_ov002_022cd65c.f10;
    data_ov002_022d008c.fcf4 = 0xffff;
    if (data_ov002_022cd65c.f8 == 3) {
        func_ov002_021b077c(0);
    } else if (data_ov002_022d008c.fd0c == 0 || data_ov002_022cd664[data_ov002_022cd65c.f10] != 2) {
        func_ov002_021d46ac(1, 0, 0, 0);
        func_ov002_021d46ac((data_ov002_022d008c.fcec ? 0x8000 : 0) | 0x55, 0, 5, 0);
        func_ov002_021d46ac(((1 - data_ov002_022d008c.fcec) ? 0x8000 : 0) | 0x55, 0, 5, 0);
    }
    return 1;
}
