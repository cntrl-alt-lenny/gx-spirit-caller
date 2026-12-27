struct A0_t {
    unsigned short field_0;
    unsigned short bit0 : 1;
    unsigned short rest : 15;
};

struct A1_t {
    unsigned short field_0;
    unsigned short pad_bit0 : 1;
    unsigned short field2_bits : 5;
    unsigned short rest : 10;
};

typedef struct {
    char pad_000[0x5b4];
    int field_5b4;
} data_ov002_022ce288_t;
extern data_ov002_022ce288_t data_ov002_022ce288;

extern int Card_GetFrame(int id);
extern int Card_IsMonster(int id);
extern void Ov002_RequestDiscardCostByCategory(int player, int count, int category);
extern int Ov002_StartMarkOncePerTurn(struct A0_t *effect, struct A1_t *a1);

int Ov002_StartDiscardByCategoryAndMarkUse(struct A0_t *a0, struct A1_t *a1) {
    int r4 = Card_GetFrame(a1->field_0);

    if (Card_IsMonster(a1->field_0) != 0) {
        unsigned int bits = a1->field2_bits;
        if (bits >= 5 && bits <= 10) {
            r4 = 7;
        }
    }
    switch (data_ov002_022ce288.field_5b4) {
    case 0:
        Ov002_RequestDiscardCostByCategory(a0->bit0, 1, r4);
        data_ov002_022ce288.field_5b4++;
        return 0;
    case 1:
        Ov002_StartMarkOncePerTurn(a0, a1);
        data_ov002_022ce288.field_5b4++;
        return 0;
    default:
        return 1;
    }
}
