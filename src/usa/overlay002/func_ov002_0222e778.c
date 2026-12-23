typedef unsigned short u16;
typedef struct { u16 value; u16 bit0:1; u16 rest:15; } Self;
struct State { char pad[0x5a8]; int state; int count; };
struct Player { char pad[0xcec]; int side; };
struct Selection { char pad[0xb0]; u16 index; };
extern struct State data_ov002_022ce1a8;
extern struct Player data_ov002_022d008c;
extern struct Selection data_ov002_022d0d8c;
extern int data_ov002_022cd664[];
extern char data_ov002_022cf08c[];
extern void func_ov002_021e2a4c(int unused0);
extern void func_ov002_021e2b6c(int unused0);
extern int func_ov002_021ff37c(Self *self, int unused1);
extern void func_ov002_0226aec4(int arg0, int arg1);
extern void func_ov002_0226afa4(int arg0, int arg1);
extern int func_ov002_0227acc8(int side, void *p, int c, int d);
int func_ov002_0222e778(Self *self, int unused1) {
    int side = data_ov002_022d008c.side ^ data_ov002_022ce1a8.count;
    switch (data_ov002_022ce1a8.state) {
    case 128:
        func_ov002_021e2a4c((int)self);
        data_ov002_022ce1a8.count = 0;
        return 127;
    case 127: {
        int saved = self->bit0;
        int result;
        self->bit0 = (u16)side;
        result = func_ov002_021ff37c(self, unused1);
        self->bit0 = (u16)saved;
        if (result == 0) return 100;
        if (data_ov002_022cd664[side] == 1)
            data_ov002_022d0d8c.index = 1;
        else
            func_ov002_0226afa4(side, self->value);
        return 126;
    }
    case 126:
        if (data_ov002_022d0d8c.index == 0) return 100;
        func_ov002_0226aec4(side, self->value);
        return 125;
    case 125:
        func_ov002_0227acc8(side, data_ov002_022cf08c + (side & 1) * 0x868 + 0x120 + data_ov002_022d0d8c.index * 4, 1, self->value << 16);
        return 100;
    case 100: {
        int count = ++data_ov002_022ce1a8.count;
        if (count < 2) return 127;
        func_ov002_021e2b6c(count);
        return 0;
    }
    default: return 0;
    }
}
