typedef unsigned short u16;

struct Obj_02293c68 {
    char pad0[0x52];
    u16 unk_52;
};

extern struct Obj_02293c68 *data_ov004_02293c68;

u16 func_ov004_021fc2c0(void) {
    return data_ov004_02293c68->unk_52;
}
