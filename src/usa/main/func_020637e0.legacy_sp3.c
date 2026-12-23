typedef struct {
    char pad_00[0x44];
    int field_44;
    char pad_48[0x04];
    int field_4c;
    char pad_50[0x0c];
    int field_5c;
    char pad_60[0x06];
    unsigned short field_66;
} Obj_02063ae0_t;
struct F020639a0 {
    char pad[144];
    int f144;
    int f148;
};
extern void func_0206392c(struct F020639a0 *self);
extern int func_02063954(void *self);
extern int func_02063a6c(Obj_02063ae0_t *a, int b, int c, void *d, int arg5, int *out);
extern int func_02063c30(void *a0, int a1, void *a2, int a3);
extern int func_02064228(void *self, int value);
extern int func_02064338(void *self);
extern int func_02064364(void *self, int unused1, unsigned char *unused2, int d);
extern int func_0206440c(int a, int b);
extern unsigned int func_02064430(unsigned char *data, int offset);

int func_020637e0(Obj_02063ae0_t *self, int type, unsigned char *data, int len) {
    int seq;
    int out;
    int value;
    if (len < 7) {
        return func_02064364(self, type, data, len) != 0;
    }
    seq = func_02064430(data, 3);
    value = func_02064430(data, 5);
    if (func_02064228(self, value) == 0) return 0;
    if (seq == self->field_66) {
        func_0206392c((struct F020639a0 *)self);
        if (func_02063c30(self, type, data + 7, len - 7) == 0) return 0;
        return func_02063954(self) != 0;
    }
    if (func_0206440c(seq, self->field_66) < 0) {
        func_0206392c((struct F020639a0 *)self);
        return 1;
    }
    if (func_02063a6c(self, type, seq, data + 7, len - 7, &out) == 0) return 0;
    if (out != 0) {
        if (func_02064338(self) == 0) return 0;
    }
    return 1;
}
