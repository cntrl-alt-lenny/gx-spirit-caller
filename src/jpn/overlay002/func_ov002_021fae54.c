typedef unsigned short u16;
typedef unsigned int u32;
typedef struct { u16 id; u16 player:1; u16 unused:5; u16 kind:6; u16 rest:4; u32 pad; u16 masks[2]; u16 count; } Self;
typedef struct { u32 low:13; u32 flag:1; u32 mid:8; u32 value:8; u32 high:2; u32 pad[4]; } Entry;
typedef struct { char pad[0x30]; Entry entries[1]; } Table;
extern char data_ov002_022cf08c[];
extern struct { char pad[0x5b4]; int state; } data_ov002_022ce1a8;
extern struct { char pad[0xd70]; int player, a, b; } data_ov002_022d008c;
extern void func_ov002_021ae320(int a, int b);
extern int func_ov002_021dea94(int arg0, int arg1);
extern int func_ov002_021e7494(void *arg0, int arg1, int arg2);
extern void func_ov002_02259274(int arg0, int arg1, int arg2);
extern int func_ov002_0225930c(void);
extern int func_ov002_0229acd0(int a, int b, int c, int d);
int func_ov002_021fae54(Self *self) {
    int count = 2;
    int player, a, b;
    Table *table;
    Entry *entry;
    if (self->kind == 0x23) return 1;
    if (self->id == 0x195c) count = 3;
    switch (data_ov002_022ce1a8.state) {
    case 0:
        self->masks[1] = 0;
        self->masks[0] = 0;
        self->count = 0;
        func_ov002_021ae320(self->player, 0x12);
        data_ov002_022ce1a8.state++;
        return 0;
    case 1:
        func_ov002_02259274(self->player, 1, (int)func_ov002_021e7494);
        data_ov002_022ce1a8.state++;
        return 0;
    case 2:
        if (func_ov002_0225930c()) {
            player = data_ov002_022d008c.player;
            a = data_ov002_022d008c.a;
            b = data_ov002_022d008c.b;
            table = (Table *)(data_ov002_022cf08c + (player & 1) * 0x868);
            self->masks[player] |= 1 << (a + b);
            entry = &table->entries[a + b];
            func_ov002_0229acd0(0x28, player, a + b, entry->value * 2 + entry->flag);
            self->count++;
            if (self->count < count) {
                data_ov002_022ce1a8.state--;
                return 0;
            }
            func_ov002_021dea94(self->player, self->masks[0] | (self->masks[1] << 16));
            return 1;
        } else {
            data_ov002_022ce1a8.state = 0;
            func_ov002_0229acd0(0x29, 0, 0, 0);
            return 0;
        }
    }
    return 0;
}
