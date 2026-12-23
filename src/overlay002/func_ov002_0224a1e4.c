struct Ov002Player {
    char _p0[0x10];
    unsigned int count10;
    unsigned int count14;
    char _p1[0x868 - 0x18];
};

struct Ov002Count {
    unsigned int count;
    char _p0[0x868 - 4];
};

extern struct Ov002Player data_ov002_022cf16c[];
extern struct Ov002Count data_ov002_022cf17c[];
extern struct Ov002Count data_ov002_022cf180[];
extern void func_ov002_02253458(int player, int area, int index);

void func_ov002_0224a1e4(int player) {
    unsigned int i;

    i = 0;
    if (data_ov002_022cf17c[player & 1].count > i) {
        do {
            func_ov002_02253458(player, 13, i);
            i++;
        } while (i < data_ov002_022cf16c[player & 1].count10);
    }
    i = 0;
    if (data_ov002_022cf180[player & 1].count > i) {
        do {
            func_ov002_02253458(player, 14, i);
            i++;
        } while (i < data_ov002_022cf16c[player & 1].count14);
    }
}
