extern int Card_GetType(int id);
extern int Ov002_IsUnaffectedByTrap(int a0, int a1, int flag);
extern int Ov002_IsUnaffectedBySpell(int a0, int a1, int flag);
extern int func_ov002_021b3160(int a0, int a1, int id, int a3);

int func_ov002_021b30d8(int a0, int a1, int id, int a3) {
    if (Card_GetType(id) == 0x17) {
        if (Ov002_IsUnaffectedByTrap(a0, a1, a0 != a3) != 0)
            return 0;
    } else {
        if (Ov002_IsUnaffectedBySpell(a0, a1, a0 != a3) != 0)
            return 0;
    }
    return func_ov002_021b3160(a0, a1, id, a3);
}
