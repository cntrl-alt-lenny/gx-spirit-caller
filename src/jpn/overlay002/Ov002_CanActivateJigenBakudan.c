typedef struct {
    unsigned short bit0 : 1;
    unsigned short field : 5;
    unsigned short type : 6;
    unsigned short rest : 4;
} data_field_t;
extern char data_ov002_022cf0cc[];
extern int Ov002_CanTribute(int player, int target, int slot);
int Ov002_CanActivateJigenBakudan(void *a) {
    data_field_t *f = (data_field_t *)((char *)a + 2);
    if (f->type == 2) {
        int bit0 = f->bit0;
        int field = f->field;
        if ((*(unsigned int *)(data_ov002_022cf0cc + (bit0 & 1) * 0x868 + field * 0x14) >> 5 & 1) == 0)
            return 0;
        if (Ov002_CanTribute(bit0, bit0, field) == 0)
            return 0;
    }
    return 1;
}
