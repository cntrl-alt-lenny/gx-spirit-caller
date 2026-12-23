typedef struct {
    char pad0[0x40];
    int state;
    char pad44[0x10];
    int field54;
} Ov004State;

extern Ov004State *data_ov004_02293c68;

void func_ov004_021fcc10(int value) {
    Ov004State *s = data_ov004_02293c68;
    if ((unsigned int)(s->state - 9) > 1) {
        s->field54 = value;
    }
}
