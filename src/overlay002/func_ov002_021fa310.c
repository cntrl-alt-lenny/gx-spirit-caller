typedef struct {
    unsigned short id;
    unsigned short side : 1;
    unsigned short rest : 15;
    unsigned short unk4;
    unsigned short low : 8;
    unsigned short count : 8;
    unsigned short bits;
} Entry;
extern struct { char pad[0x5b4]; int state; } data_ov002_022ce288;
extern struct { char pad[0xd74]; int a; int b; } data_ov002_022d016c;
extern int data_ov002_022be120[];
extern int Card_GetName(int a0);
extern void Ov002_FormatText(void *buf, int fmtId, int val);
extern void func_ov002_021ae400(int a, int b);
extern void Ov002_StartSlotSelection(int arg0, int arg1, int arg2);
extern int Ov002_EffectFitsSlot(int a0, int a1, int a2);
extern int Ov002_IsTargetPicked(void);
extern void Ov002_SendSlotsWithoutSourceId(unsigned short *p, int arg1);
int func_ov002_021fa310(Entry *p) {
    char buf[256];
    switch (data_ov002_022ce288.state) {
    case 0:
        p->count = 0;
        p->bits = 0;
        data_ov002_022ce288.state++;
    case 1:
        Ov002_FormatText(buf, 0x143, Card_GetName(data_ov002_022be120[p->count]));
        func_ov002_021ae400(p->side, (int)buf);
        Ov002_StartSlotSelection(p->side, p->id, (int)Ov002_EffectFitsSlot);
        data_ov002_022ce288.state++;
        return 0;
    case 2:
        if (Ov002_IsTargetPicked()) {
            p->bits |= 1 << (data_ov002_022d016c.a + data_ov002_022d016c.b);
            p->count++;
            if (p->count < 3) {
                data_ov002_022ce288.state--;
                return 0;
            } else {
                data_ov002_022ce288.state++;
                return 0;
            }
        }
        data_ov002_022ce288.state = 0;
        return 0;
    case 3:
        Ov002_SendSlotsWithoutSourceId((unsigned short *)p, p->bits << (p->side * 16));
        data_ov002_022ce288.state++;
        return 0;
    default:
        return 1;
    }
}
