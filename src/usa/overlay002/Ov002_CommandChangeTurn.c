extern unsigned short data_ov002_022ce870[];
extern struct { int pad[0x33b]; int fcec; int fcf0; int pad2; int fcf8; char pad3[0x20]; int fd1c; int fd20; } data_ov002_022d008c;
extern struct { char _pad0[4]; int f4; } data_ov002_022cd65c;
extern char data_ov002_022cf08c[];
extern void func_ov002_021b0a74(int, int);
extern int func_ov002_0229acd0(int, int, int, int);

void Ov002_CommandChangeTurn(void)
{
    int flag = (data_ov002_022ce870[0] & 0x8000) != 0;
    int s;
    data_ov002_022d008c.fcec ^= 1;
    data_ov002_022d008c.fcf0 += 1;
    data_ov002_022d008c.fd1c = 0;
    data_ov002_022d008c.fd20 = 0;
    data_ov002_022d008c.fcf8 = 7;
    s = data_ov002_022cd65c.f4;
    func_ov002_021b0a74(0x38, *(int *)(data_ov002_022cf08c + (s & 1) * 0x868) < *(int *)(data_ov002_022cf08c + ((s ^ 1) & 1) * 0x868));
    func_ov002_0229acd0(5, 1 - flag, 0, 0);
    *(int *)((char *)data_ov002_022ce870 + 0x80c) = 0;
}
