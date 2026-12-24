struct Ov002Slot {
    unsigned int id : 13;
    unsigned int flag : 1;
    unsigned int pad : 8;
    unsigned int group : 8;
    unsigned int pad2 : 2;
};
extern char data_ov002_022cf08c[];
extern int Card_IsMonster(int x);
extern unsigned int Card_GetType(int id);
extern int Ov002_GoesToGrave(int arg0);
extern void Ov002_AddToCardList(int a, int b, int c);
void func_ov002_02251ac8(int player, int unused, int idx) {
    int offset = (player & 1) * 0x868;
    struct Ov002Slot *row = (struct Ov002Slot *)(offset + (int)data_ov002_022cf08c + 0x120);
    int id = row[idx].id;
    if (Card_IsMonster(id) == 0) return;
    if (Card_GetType(id) != 17) return;
    if (Ov002_GoesToGrave(row[idx].group * 2 + row[idx].flag) == 0) return;
    Ov002_AddToCardList(player, 11, idx);
}










