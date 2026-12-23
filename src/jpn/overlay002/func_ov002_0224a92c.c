extern char data_ov002_022cf08c[];
extern char data_ov002_022cf0a0[];
extern unsigned int func_0202b83c(int id);
extern int func_0202e1e0(int x);
extern int func_ov002_021b9048(int a, int b);
extern void func_ov002_02253370(int player, int kind, int idx);
struct Slot { unsigned id:13; unsigned rest:19; };
void func_ov002_0224a92c(int player, int card) {
    int idx = 0;
    struct Slot *row;
    char *base;
    int side = player & 1;
    if (*(unsigned int *)((unsigned int)data_ov002_022cf0a0 + 0x868 * side) <= idx) return;
    {
        base = (char *)((unsigned int)data_ov002_022cf08c + 0x868 * side);
        row = (struct Slot *)(data_ov002_022cf08c + 0x868 * side + 0x418);
        do {
            unsigned int id = row->id;
            unsigned int attr;
            if (func_0202e1e0(id) != 0) {
                attr = func_0202b83c(card);
                if (func_ov002_021b9048(id, attr) != 0) {
                func_ov002_02253370(player, 14, idx);
            }
            }
            idx++;
            row++;
        } while (idx < *(unsigned int *)(base + 0x14));
    }
}














