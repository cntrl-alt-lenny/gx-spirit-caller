struct Player {
    char pad0[0xc];
    unsigned int count;
    char pad1[0x868 - 0x10];
};
struct Count {
    unsigned int count;
    char pad[0x864];
};
extern struct Player data_ov002_022cf16c[];
extern struct Count data_ov002_022cf178[];

int func_ov002_0228c924(int side, int (*filter)(int, int, unsigned int), int (*score)(int, unsigned int))
{
    unsigned int i;
    int result;
    int max;

    result = -1;
    max = 0;
    i = 0;

    if (i < data_ov002_022cf178[side & 1].count) {
        do {
            if (filter(side, 0xb, i)) {
                int value = score(side, i);
                if (value > max) {
                    max = value;
                    result = i;
                }
            }
            i++;
        } while (i < data_ov002_022cf16c[side & 1].count);
    }
    return result;
}
