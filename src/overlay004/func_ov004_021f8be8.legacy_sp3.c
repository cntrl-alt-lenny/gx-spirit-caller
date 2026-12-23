extern int func_0208a4ec(void *a0, void *a1, void *a2);

struct Obj_02293c34 {
    char unk_00[0x90];
    char unk_90[1];
};

extern struct Obj_02293c34 *data_ov004_02293c34;

int func_ov004_021f8be8(void *a0) {
    return func_0208a4ec(data_ov004_02293c34->unk_90, 0, a0);
}
