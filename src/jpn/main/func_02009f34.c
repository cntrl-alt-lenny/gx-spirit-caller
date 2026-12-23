typedef struct {
    char pad[0x38];
    int seed;
} State_02009f50;

extern State_02009f50 data_02103fcc;
extern unsigned char data_02104e6c[];
extern void func_020a985c(int seed);
extern int func_020a9828(void);

void func_02009f34(void) {
    int i;
    int dec;
    unsigned char *p;

    func_020a985c(data_02103fcc.seed);
    p = data_02104e6c;
    for (i = 0; i < 26; i++, p += 0x1c) {
        switch (p[0x156c]) {
        case 0:
            continue;
        case 1:
            dec = func_020a9828() % 4;
            break;
        case 2:
            dec = func_020a9828() % 4 + 1;
            break;
        case 3:
        case 4:
            dec = func_020a9828() % 4 + 2;
            break;
        default:
            dec = 0;
            break;
        }
        if (p[0x156d] < dec) {
            p[0x156d] = 0;
        } else {
            p[0x156d] = p[0x156d] - dec;
        }
    }
}
