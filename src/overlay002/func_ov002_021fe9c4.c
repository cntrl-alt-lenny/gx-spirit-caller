struct State {
    int first[2];
    int second[2];
    int third[2];
    int flag;
    int field7;
    int field8;
    int field9;
    int field10;
    int field11;
};
extern unsigned int Card_GetType(int id);
extern unsigned int Card_GetIcon(int id);
extern int Card_IsMonster(int id);
extern int IsValue12D3Or147E(int card);
extern void Ov002_CollectEffectNegationFlags(struct State *state);

int func_ov002_021fe9c4(int player, int id)
{
    struct State state;
    Ov002_CollectEffectNegationFlags(&state);
    if (IsValue12D3Or147E(id)) return 0;
    if (Card_GetType(id) == 0x17) {
        if (state.first[player] == 2 && id != 0x1302) return 1;
        if (state.first[player] == 1) return 1;
        if (state.field7 && Card_GetIcon(id) == 4) return 1;
    } else {
        if (state.second[player]) return 1;
        if (state.field8 && Card_GetIcon(id) == 4) return 1;
        if (state.field10 && (Card_GetIcon(id) == 3 || Card_IsMonster(id))) return 1;
        if (state.field9 && Card_GetIcon(id) == 2) return 1;
    }
    return 0;
}
