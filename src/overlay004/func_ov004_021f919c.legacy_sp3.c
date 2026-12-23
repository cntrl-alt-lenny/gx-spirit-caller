typedef struct {
    char pad[0x14];
    int unk_14;
} Obj;

extern Obj *data_ov004_02293c3c;

int func_ov004_021f919c(void) {
    return data_ov004_02293c3c->unk_14 != 0;
}
