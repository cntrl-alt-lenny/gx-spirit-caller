typedef struct { unsigned short id; unsigned short bit0:1; unsigned short rest:15; } Self;
extern struct { char pad[0x5b4]; int state; } data_ov002_022ce288;
extern struct { char pad[0xd70]; int a; int b; int c; } data_ov002_022d016c;
extern void func_ov002_021ae400(int a, int b);
extern int Ov002_SendSlotWithoutSourceId(void *arg0, int arg1, int arg2);
extern int func_ov002_021f40f4(unsigned short *p);
extern int Ov002_EffectFitsSlot(int a0, int a1, int a2);
extern void Ov002_StartSlotSelection(int arg0, int arg1, int arg2);
extern int Ov002_IsTargetPicked(void);
extern void func_ov002_0226aea8(int arg0, int arg1, int arg2, int arg3);
int Ov002_StartTranscendentWings(Self *self) {
    switch (data_ov002_022ce288.state) {
    case 0:
        func_ov002_021ae400(self->bit0, 0x3a);
        Ov002_StartSlotSelection(self->bit0, self->id, (int)Ov002_EffectFitsSlot);
        data_ov002_022ce288.state++;
        return 0;
    case 1:
        if (Ov002_IsTargetPicked()) {
            Ov002_SendSlotWithoutSourceId(self, data_ov002_022d016c.a, data_ov002_022d016c.b + data_ov002_022d016c.c);
            data_ov002_022ce288.state++;
            return 0;
        } else {
            data_ov002_022ce288.state--;
            return 0;
        }
    case 2:
        func_ov002_0226aea8(self->bit0, func_ov002_021f40f4(&self->id), 0, 0);
        return 1;
    default:
        return 1;
    }
}
