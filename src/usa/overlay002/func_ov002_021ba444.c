struct Player { char pad[0x18]; unsigned int count; char pad2[0x384]; int slots[306]; };
struct Count { unsigned int count; char pad[0x864]; };
extern struct Player data_ov002_022cf08c[];
extern struct Count data_ov002_022cf0a4[];
extern void func_ov002_021b90e4(int *dst, const int *src);
extern int func_ov002_021b9118(int *a, int *b);
int func_ov002_021ba444(int player, int *value) {
    unsigned int index = 0;
    player &= 1;
    if (index < data_ov002_022cf0a4[player].count) {
        do {
            if (func_ov002_021b9118(&data_ov002_022cf08c[player].slots[index], value)) {
                --data_ov002_022cf0a4[player].count;
                if (index < data_ov002_022cf0a4[player].count) {
                    do {
                        func_ov002_021b90e4(&data_ov002_022cf08c[player].slots[index], &data_ov002_022cf08c[player].slots[index + 1]);
                        ++index;
                    } while (index < data_ov002_022cf08c[player].count);
                }
                return 1;
            }
            ++index;
        } while (index < data_ov002_022cf08c[player].count);
    }
    return 0;
}
