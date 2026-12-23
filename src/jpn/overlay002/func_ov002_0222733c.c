typedef unsigned short u16;

struct S {
    u16 f0;
    u16 bit0 : 1;
    u16 rest : 15;
};

struct State {
    char pad[0x5a8];
    int state;
};

struct Count {
    int count;
    char pad[0x864];
};

struct Player {
    char pad0[0x120];
    int list[(0x868 - 0x120) / 4];
};

extern struct State data_ov002_022ce1a8;
extern struct Count data_ov002_022cf098[];
extern struct Player data_ov002_022cf08c[];

extern void func_ov002_021e2a4c(int unused0);
extern int func_ov002_0225761c(void *self);
extern int func_ov002_021de318(int a, int b);
extern void func_ov002_021d7b2c(int a, void *b, int c);
extern void func_ov002_021e2b6c(int unused0);

int func_ov002_0222733c(struct S *self) {
    switch (data_ov002_022ce1a8.state) {
    case 0x80:
        func_ov002_021e2a4c(data_ov002_022ce1a8.state);
        func_ov002_021de318((int)self, func_ov002_0225761c(self));
        return 0x7f;
    case 0x7f: {
        int player = 1 - self->bit0;
        if (data_ov002_022cf098[player & 1].count != 0) {
            func_ov002_021d7b2c(player, data_ov002_022cf08c[player & 1].list, 0);
            return 0x7f;
        }
        func_ov002_021e2b6c(player);
        return 0;
    }
    }
    return 0;
}
