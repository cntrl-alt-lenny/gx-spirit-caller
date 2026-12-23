struct Slot { unsigned id : 13; };
struct Count { unsigned count; char pad[0x864]; };
struct Side { char pad[0x1c]; unsigned count; char pad2[0x5b0]; struct Slot slots[166]; };
extern struct Count data_ov002_022cf0a8[];
extern struct Side data_ov002_022cf08c[];
extern int func_0202e1e0(int x);
extern unsigned int func_0202b824(int id);
extern int func_ov002_021c97ac(int player, int kind, int extra);
extern void func_ov002_02253370(int player, int kind, int idx);
void func_ov002_02251b54(int player, int card) {
    unsigned i = 0;
    if (i < data_ov002_022cf0a8[player & 1].count) {
        do {
            int id = data_ov002_022cf08c[player & 1].slots[i].id;
            if (func_0202e1e0(id) != 0 &&
                func_0202b824(id) == func_0202b824(card) &&
                func_ov002_021c97ac(player, 15, i) != 0)
                func_ov002_02253370(player, 15, i);
            i++;
        } while (i < data_ov002_022cf08c[player & 1].count);
    }
}

