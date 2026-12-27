extern int data_021064a8[];

int Ov002_IsNewDuelBonus(int bonus) {
    if (bonus <= 7) {
        return 0;
    }
    if (bonus >= 0x70) {
        return 0;
    }
    return !(((unsigned)data_021064a8[bonus / 32] >> (bonus % 32)) & 1);
}
