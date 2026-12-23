struct Player { char pad[0xc]; unsigned int count; char pad2[0x110]; int slots[466]; };
struct Count { unsigned int count; char pad[0x864]; };
extern struct Player data_ov002_022cf08c[];
extern struct Count data_ov002_022cf098[];
extern void func_ov002_021b90e4(int *dst, const int *src);
extern int func_ov002_021b9118(int *a, int *b);
extern void *func_ov002_0229cc4c(void *dst, int size);
int func_ov002_021c3714(int player, int *value) {
    unsigned int index = 0;
    player &= 1;
    if (index < data_ov002_022cf098[player].count) {
        do {
            if (func_ov002_021b9118(&data_ov002_022cf08c[player].slots[index], value)) {
                --data_ov002_022cf098[player].count;
                if (index < data_ov002_022cf098[player].count) {
                    do {
                        func_ov002_021b90e4(&data_ov002_022cf08c[player].slots[index], &data_ov002_022cf08c[player].slots[index + 1]);
                        ++index;
                    } while (index < data_ov002_022cf08c[player].count);
                }
                func_ov002_0229cc4c(&data_ov002_022cf08c[player].slots[data_ov002_022cf098[player].count], 4);
                return 1;
            }
            ++index;
        } while (index < data_ov002_022cf08c[player].count);
    }
    return 0;
}
