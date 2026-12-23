struct Self { unsigned short id; unsigned short b0 : 1; unsigned short rest : 15; };

struct Player {
    unsigned int lo : 25;
    unsigned int flag : 7;
    char pad[0x868 - 4];
};

struct Global {
    char pad0[0xd0];
    unsigned int fd0;
    char pad1[0xcec - 0xd4];
    int fcec;
};

extern struct Global data_ov002_022d008c;
extern struct Player data_ov002_022cf1a8[];
extern int func_ov002_021ff2cc(struct Self *p, int unused1);
extern int func_ov002_021b3dec(int a, int b, int c);

int func_ov002_02201524(struct Self *self, int arg) {
    if (arg != 0)
        return 0;
    if (data_ov002_022d008c.fcec != self->b0)
        return 0;
    if (data_ov002_022d008c.fd0 & 1)
        return 0;
    if (func_ov002_021ff2cc(self, arg) == 0)
        return 0;
    if (!(data_ov002_022cf1a8[self->b0 & 1].flag & 1))
        return 0;
    if (func_ov002_021b3dec(self->b0, 0xb, self->id) != 0)
        return 1;
    return 0;
}
