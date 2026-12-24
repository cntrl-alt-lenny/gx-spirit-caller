extern struct {
    unsigned short flags;
    unsigned short a;
    unsigned short b;
    char pad[0x806];
    int state;
    int count;
} data_ov002_022ce870;
extern int func_ov002_021affbc(void);
extern int func_ov002_0229acd0(int, int, int, int);
extern int Ov002_IsScreenCommandBusy(int arg);

void Ov002_CommandShowDieRoll(void)
{
    int flag = (data_ov002_022ce870.flags & 0x8000) != 0;
    int a = data_ov002_022ce870.a;
    int b = data_ov002_022ce870.b;
    if (data_ov002_022ce870.count == 0) {
        func_ov002_021affbc();
        func_ov002_0229acd0(0x38, flag, a, b);
        data_ov002_022ce870.count++;
    } else {
        if (Ov002_IsScreenCommandBusy(0x38) == 0)
            data_ov002_022ce870.state = 0;
    }
}
