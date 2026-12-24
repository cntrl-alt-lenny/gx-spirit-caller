extern struct { unsigned short f0; unsigned short f2; char pad[0x80c - 4]; int f80c; int f810; } data_ov002_022ce870;
extern char data_ov002_022cf1a8[];
extern void Ov002_SetPlayerFlag(int, int, int);
extern int func_ov002_0229acd0(int, int, int, int);
extern int Ov002_IsScreenCommandBusy(int arg);

void Ov002_CommandSetHandOpen(void)
{
    int flag = (data_ov002_022ce870.f0 & 0x8000) != 0;
    int v = data_ov002_022ce870.f2;

    switch (data_ov002_022ce870.f810) {
    case 0:
        Ov002_SetPlayerFlag(flag, 1, v);
        func_ov002_0229acd0(0x12, flag, v, 0);
        if (v != 0) {
            *(int *)(data_ov002_022cf1a8 + (flag & 1) * 0x868) |= 4;
        }
        data_ov002_022ce870.f810 += 1;
        break;
    case 1:
        if (Ov002_IsScreenCommandBusy(0x12) == 0) {
            data_ov002_022ce870.f80c = 0;
        }
        break;
    }
}
