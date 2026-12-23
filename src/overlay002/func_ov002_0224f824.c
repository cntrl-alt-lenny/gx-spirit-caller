typedef struct { unsigned int id : 13; unsigned int rest : 19; } Card;
typedef struct { unsigned int count; char pad[0x864]; } Count;
typedef struct { char pad0[0x14]; unsigned int count; char pad1[0x400]; Card cards[1]; char pad2[0x44c]; } Player;
extern Player data_ov002_022cf16c[];
extern Count data_ov002_022cf180[];
extern int func_0202eac8(int id);
extern void func_ov002_02253458(int player, int kind, int idx);

void func_ov002_0224f824(int player) {
    unsigned int i = 0;
    if (data_ov002_022cf180[player & 1].count > i) {
        do {
            if (func_0202eac8(data_ov002_022cf16c[player & 1].cards[i].id) != 0)
                func_ov002_02253458(player, 14, i);
            i++;
        } while (i < data_ov002_022cf16c[player & 1].count);
    }
}
