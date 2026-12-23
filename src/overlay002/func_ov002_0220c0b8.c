struct Self0220c0b8 {
    unsigned short id;
    unsigned short side : 1;
    unsigned short rest : 15;
};

struct Player0220c0b8 {
    char pad0[0xc];
    unsigned int count;
    char pad10[0x868 - 0x10];
};

struct Count0220c0b8 {
    unsigned int count;
    char pad4[0x868 - 4];
};

extern struct Player0220c0b8 data_ov002_022cf16c[];
extern struct Count0220c0b8 data_ov002_022cf178[];
extern int func_ov002_021ca698(int arg0, int arg1);
extern int func_ov002_022536e8(int player, int arg1, int arg2);

int func_ov002_0220c0b8(struct Self0220c0b8 *self) {
    int i;
    if (func_ov002_021ca698(self->side, self->side) == 0)
        return 0;
    i = 0;
    if (i < data_ov002_022cf178[self->side & 1].count) {
        do {
            if (func_ov002_022536e8(self->side, self->id, i) != 0)
                return 1;
            i++;
        } while (i < data_ov002_022cf16c[self->side & 1].count);
    }
    return 0;
}
