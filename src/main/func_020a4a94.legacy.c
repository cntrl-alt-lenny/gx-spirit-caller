typedef struct {
    unsigned char pad[0x51c];
    void (*fn)(int event, unsigned short *arg);
} Vt;

extern Vt *data_021a98f8;

void func_020a4a94(unsigned short *p) {
    if (p[1] != 0) {
        return;
    }
    switch (p[2]) {
    case 7:
    case 9:
        break;
    case 0x15:
        data_021a98f8->fn(9, p);
        break;
    case 0x19:
    case 0x1a:
        break;
    default:
        break;
    }
}
