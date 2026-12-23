typedef unsigned short u16;
typedef unsigned int u32;
typedef struct { u16 f0; u16 flag0:1; u16 field:5; u16 rest:10; u16 pad:6; u16 value:9; u16 end:1; } Card021c1e44;
typedef struct { u32 id:13; u32 bit:1; u32 pad:8; u32 sub:8; u32 end:2; char tail[16]; } Slot;
typedef struct { char pad[0x5a8]; int state; int counter; } State;
extern State data_ov002_022ce1a8;
extern char data_ov002_022cf08c[];
extern char data_ov002_022cf0c4[];
extern char data_ov002_022d0d8c[];
extern int func_ov002_021c1d64(Card021c1e44 *a0, int a1, int a2);
extern int func_ov002_021c194c(int a, int b, int c);
extern int func_ov002_021d58dc(int arg0, int arg1, unsigned short arg2, int arg3, unsigned short arg4);
extern void func_ov002_021d7010(int a, int b, int c);
extern int func_ov002_022579d0(int a, int b);
extern void func_ov002_0226af44(int arg0, int arg1, int arg2);
int func_ov002_02231a98(Card021c1e44 *self) {
    int side, off, row;
    Slot *slot;
    switch (data_ov002_022ce1a8.state) {
    case 0x80: {
        row = self->field * 20;
        side = self->flag0;
        off = (side & 1) * 0x868;
        slot = &((Slot *)(data_ov002_022cf08c + off + 0x30))[self->field];
        if (self->value != slot->sub * 2 + slot->bit) return 0;
        if (*(u16 *)(data_ov002_022cf0c4 + off + row) == 0) return 0;
        if (func_ov002_022579d0((int)self, 1-side) == 0) return 0;
        func_ov002_0226af44(1-self->flag0, self->f0, self->flag0);
        return 0x7d;
    }
    case 0x7d:
        data_ov002_022ce1a8.counter = (*(u16 *)(data_ov002_022d0d8c + 0xb0) >> 8) & 0xff;
        return 0x7c;
    case 0x7c:
        if (func_ov002_021c1d64(self, self->flag0, self->field) != 0) return 0;
        if (func_ov002_021c194c(self->flag0, self->field, self->f0) == 0) return 0;
        if (func_ov002_021c1d64(self, 1-self->flag0, data_ov002_022ce1a8.counter) != 0) return 0;
        if (func_ov002_021c194c(1-self->flag0, data_ov002_022ce1a8.counter, self->f0) == 0) return 0;
        func_ov002_021d58dc(self->flag0, self->field, self->f0, 5, (u16)(1-self->flag0));
        func_ov002_021d58dc(1-self->flag0, data_ov002_022ce1a8.counter, self->f0, 5, self->flag0);
        func_ov002_021d7010(self->flag0,
            (u16)((unsigned char)self->flag0 | ((unsigned char)self->field << 8)),
            (u16)((unsigned char)(1-self->flag0) | ((unsigned char)data_ov002_022ce1a8.counter << 8)));
        return 0;
    default: return 0;
    }
}













