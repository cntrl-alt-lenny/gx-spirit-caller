typedef struct {
    volatile int field_0;
    int field_4;
    int field_8;
    int field_c;
    int field_10;
    char _pad_14[4];
    int field_18;
    volatile int field_1c;
} Obj_t;

void FS_InitFile(Obj_t *file) {
    file->field_0 = 0;
    file->field_4 = file->field_0;
    file->field_1c = 0;
    file->field_18 = file->field_1c;
    file->field_8 = 0;
    file->field_10 = 0xe;
    file->field_c = 0;
}
