typedef struct {
    char pad_00[0xe4];
    unsigned short unk_e4;
} Ov004Work;

extern Ov004Work *data_ov004_02293c70;

/* defined with a void * parameter, but the value passed here is a halfword id */
extern int func_0209bff4(int id);
extern int func_0209c014(int id);

int func_ov004_021fdec4(void *obj, int msg) {
    switch (msg) {
    case 9:
        func_0209c014(data_ov004_02293c70->unk_e4);
        return 0;
    case 10:
        func_0209bff4(data_ov004_02293c70->unk_e4);
        return 0;
    case 1:
        return 4;
    }
    return 8;
}
