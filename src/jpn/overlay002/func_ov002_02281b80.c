extern unsigned int func_0202b824(int id);
extern int func_0202e1e0(int x);
extern int func_ov002_021ba500(int idx);
extern int func_ov002_021ba574(unsigned int a, unsigned int b);
extern char data_ov002_022cf08c[];
struct CountRow { unsigned int count; char pad[0x864]; };
extern struct CountRow data_ov002_022cf0a0[];
struct Slot { unsigned int id : 13; };
int func_ov002_02281b80(unsigned int player) {
    unsigned int i;
    int a = 0;
    int b = 0;
    int c = 0;

    int id;
    struct Slot *entry;
    char *row;
    i = 0;
    if (data_ov002_022cf0a0[player & 1].count > i) {
        row = data_ov002_022cf08c + (player & 1) * 0x868;
        entry = (struct Slot *)(row + 0x418);
        do {
            id = entry->id;
            if (func_0202e1e0(id)) a++;
            else if (func_0202b824(id) == 22) b++;
            else c++;
            i++;
            entry++;
        } while (i < *(unsigned int *)(row + 0x14));
    }
    if (b > a && b >= c) {
        if (func_ov002_021ba574(player, 22)) return 1;
    }
    if (c > a || !func_ov002_021ba500(player)) return 2;
    return 0;
}






