typedef struct {
    char pad0[0x40];
    int field_40;
    char pad1[0x13a8 - 0x44];
    int field_13a8;
    int field_13ac;
    int field_13b0;
} Obj_021fccb8;

extern Obj_021fccb8 *data_ov004_02293c68;

void func_ov004_021fccb8(Obj_021fccb8 *obj)
{
    data_ov004_02293c68 = obj;
    obj->field_40 = 0;
    data_ov004_02293c68->field_13a8 = 0;
    data_ov004_02293c68->field_13ac = 0;
    data_ov004_02293c68->field_13b0 = 0;
}
