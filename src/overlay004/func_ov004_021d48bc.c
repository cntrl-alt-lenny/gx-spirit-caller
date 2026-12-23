extern void func_ov004_021d3c88(void);

typedef struct {
    char pad00[0x30];
    int unk30;
    char pad34[4];
    int unk38;
    unsigned int unk3c;
} Rec;

static inline int take_flag(Rec *rec) {
    if (rec->unk38 != 0) {
        rec->unk38 = 0;
        return 1;
    }
    return 0;
}

void func_ov004_021d48bc(Rec *rec) {
    if (take_flag(rec)) {
        func_ov004_021d3c88();
    }
    if (++rec->unk3c < 8) return;
    rec->unk30 = 0x29;
    rec->unk38 = 1;
    rec->unk3c = 0;
}
