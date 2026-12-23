extern unsigned int func_0202b824(int id);
extern int func_0202e1e0(int x);
extern int func_ov002_021ca4dc(int arg0);
extern void func_ov002_02253370(int player, int kind, int index);

typedef struct {
    unsigned int id : 13;
    unsigned int side : 1;
    unsigned int pad : 8;
    unsigned int slot : 8;
    unsigned int pad2 : 2;
} Slot;
typedef struct { char pad[0x120]; Slot slots[466]; } Player;
extern Player data_ov002_022cf08c[];



void func_ov002_0224b0f8(int player, int id, int index) {
    int old = data_ov002_022cf08c[player & 1].slots[index].id;
    unsigned int attr;
    if (!func_0202e1e0(old)) return;
    attr = func_0202b824(old);
    if (attr != func_0202b824(id)) return;
    if (!func_ov002_021ca4dc(data_ov002_022cf08c[player & 1].slots[index].slot * 2 + data_ov002_022cf08c[player & 1].slots[index].side)) return;
    func_ov002_02253370(player, 11, index);
}
