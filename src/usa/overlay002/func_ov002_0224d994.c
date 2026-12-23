typedef struct Slot {
    unsigned int id : 13;
    unsigned int flag : 1;
    unsigned int pad : 8;
    unsigned int kind : 8;
    unsigned int rest : 2;
} Slot;
typedef struct Side { char pad[0x120]; Slot slots[466]; } Side;
extern Side data_ov002_022cf08c[];
extern int func_0202df24(int a, int b);
extern int func_ov002_021ca4dc(int arg0);
extern void func_ov002_02253370(int player, int kind, int idx);

void func_ov002_0224d994(int player, int arg1, int idx) {
    if (func_0202df24(data_ov002_022cf08c[player & 1].slots[idx].id, 0x12ec) == 0) return;
    if (func_ov002_021ca4dc(data_ov002_022cf08c[player & 1].slots[idx].kind * 2 + data_ov002_022cf08c[player & 1].slots[idx].flag) == 0) return;
    func_ov002_02253370(player, 0xb, idx);
}
