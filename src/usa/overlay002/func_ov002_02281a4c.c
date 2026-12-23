extern unsigned int func_0202b824(int id);
extern int func_0202e1e0(int x);
extern unsigned int func_ov002_021afff0(unsigned int x);
extern int func_ov002_021c3c10(int player);
extern char data_ov002_022cf08c[];
extern char data_ov002_022cf098[];
struct Slot { unsigned int id : 13; };
struct Row { char pad[12]; unsigned int count; char pad2[272]; struct Slot slots[466]; };
int func_ov002_02281a4c(int player, int slot) {
    unsigned int i;
    int a = 0;
    int b = 0;
    int id;
    int result;
    struct Slot *entry;
    struct Row *row;
    if (func_ov002_021c3c10(player)) {
        unsigned int kind = func_0202b824(((struct Row *)(data_ov002_022cf08c + (player & 1) * 0x868))->slots[slot].id);
        if (kind == 22) return 1;
        if (kind == 23) return 2;
        return 0;
    }

    i = 0;
    if (*(unsigned int *)(data_ov002_022cf098 + (player & 1) * 0x868) > i) {
    row = (struct Row *)(data_ov002_022cf08c + (player & 1) * 0x868);
    entry = row->slots;
    do {
        if (i < (row->count + 1) / 2) {
            id = entry->id;
            if (func_0202e1e0(id)) a++;
            else if (func_0202b824(id) == 22) b++;
        } else {
            if (func_ov002_021afff0(2)) a++;
            else b++;
        }
        i++; entry++; } while (i < row->count);
    }
    result = (int)func_ov002_021afff0(*(unsigned int *)(data_ov002_022cf098 + (player & 1) * 0x868));
    return (result >= a) + (result >= a + b);
}





