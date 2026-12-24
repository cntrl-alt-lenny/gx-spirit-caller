typedef struct {
    char pad[0x38];
    int seed;
} State_02009f50;

extern State_02009f50 gSharedState;
extern unsigned char gSave[];
extern void func_020a985c(int seed);
extern int func_020a9828(void);

void PackShop_SellSome(void) {
    int i;
    int dec;
    unsigned char *p;

    func_020a985c(gSharedState.seed);
    p = gSave;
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
