typedef struct {
    unsigned char pad[0x51c];
    void (*fn)(int event, unsigned short *arg);
} Vt;

extern Vt *gMbCommWork;

void Mb_HandleChildPortEvent(unsigned short *p) {
    if (p[1] != 0) {
        return;
    }
    switch (p[2]) {
    case 7:
    case 9:
        break;
    case 0x15:
        gMbCommWork->fn(9, p);
        break;
    case 0x19:
    case 0x1a:
        break;
    default:
        break;
    }
}
