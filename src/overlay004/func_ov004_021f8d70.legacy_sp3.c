typedef struct {
    unsigned char pad[0x18];
    unsigned char flag;
} Obj_02293c3c;

extern Obj_02293c3c *data_ov004_02293c3c;

int func_ov004_021f8d70(void) {
    if (data_ov004_02293c3c == 0) {
        return 1;
    }
    return data_ov004_02293c3c->flag == 0 ? 1 : 0;
}
