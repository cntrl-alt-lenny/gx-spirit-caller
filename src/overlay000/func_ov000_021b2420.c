struct Ov000Task {
    char pad70[0x70];
    int task;
    int f74;
    int pad78;
    int f7c;
    char pad80[0x18];
    unsigned flags;
    unsigned f9c;
};

extern struct Ov000Task data_ov000_021c9c18[2];
extern void func_ov000_021aca28(struct Ov000Task *s);

void func_ov000_021b2420(void) {
    unsigned i;

    for (i = 0; i < 2; i++) {
        func_ov000_021aca28(&data_ov000_021c9c18[i]);
    }
}
