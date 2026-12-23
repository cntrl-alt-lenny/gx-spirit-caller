typedef unsigned short u16;
typedef struct { u16 id; u16 side:1; u16 rest:15; u16 pad[2]; u16 count[2]; } Self;
typedef struct { char pad[0x5a8]; int state; int count; } State;
typedef struct { char pad[0xb0]; u16 value; u16 side; } Selection;
extern State data_ov002_022ce1a8;
extern char data_ov002_022cf098[];
extern Selection data_ov002_022d0d8c;
extern int func_ov002_02257a60(void *p, void *q);
extern void func_ov002_021ae320(int a, int b);
extern void func_ov002_021d70f0(int a, int b, int c);
extern void func_ov002_0226aec4(int arg0, int arg1);
extern int func_ov002_021e277c(int arg0);
int func_ov002_02232fa8(Self *self, void *q) {
    switch (data_ov002_022ce1a8.state) {
    case 0x80:
        if (func_ov002_02257a60(self, q) == 0) return 0;
        func_ov002_021ae320(self->side, 0x1f);
        data_ov002_022ce1a8.count = 0;
        self->count[1] = 0;
        self->count[0] = 0;
        return 0x7f;
    case 0x7f:
        if (*(int *)(data_ov002_022cf098 + (self->side & 1) * 0x868) == 0) return 0x7d;
        func_ov002_0226aec4(self->side, self->id);
        return 0x7e;
    case 0x7e:
        func_ov002_021d70f0(self->side, data_ov002_022d0d8c.value, 0);
        self->count[data_ov002_022d0d8c.side & 1]++;
        data_ov002_022ce1a8.count++;
        if (data_ov002_022ce1a8.count < 2) return 0x7f;
        return 0x7d;
    case 0x7d:
        if (self->count[self->side]) func_ov002_021e277c(self->side);
        if (self->count[1-self->side]) func_ov002_021e277c(1-self->side);
        return 0;
    }
    return 0;
}


