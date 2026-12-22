extern char data_ov002_022cf16c[];
extern char data_ov002_022cf180[];
extern void func_ov002_02253458(int player, int kind, int idx);
struct Slot { unsigned id:13; unsigned a:2; unsigned state:2; unsigned rest:15; };
void func_ov002_0224aac0(int player) {
    unsigned int idx = 0;
    struct Slot *row;
    char *base;
    int side = player & 1;
    if (*(unsigned int *)((unsigned int)data_ov002_022cf180 + 0x868 * side) <= idx) return;
    base = (char *)((unsigned int)data_ov002_022cf16c + 0x868 * side);
    row = (struct Slot *)(data_ov002_022cf16c + 0x868 * side + 0x418);
    do {
        if (row->state == 2) {
            func_ov002_02253458(player, 14, idx);
        }
        idx++;
        row++;
    } while (idx < *(unsigned int *)(base + 0x14));
}
