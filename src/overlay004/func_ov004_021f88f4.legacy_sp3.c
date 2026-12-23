typedef unsigned char u8;

typedef struct {
    u8 unused00[0x480];
    u8 key[16];
    u8 unused490[0x56];
    u8 keyMode : 2;
    u8 isAscii : 6;
} WirelessSettings;

extern WirelessSettings *data_ov004_02293c30;
extern void func_020945f4(void *, u8, unsigned int);
extern void func_02094688(const void *src, void *dst, unsigned int size);
extern int func_ov004_021f7f88(unsigned int digit);
extern int func_ov004_02200740(const u8 *, int);

void func_ov004_021f88f4(const u8 *key) {
    u8 *dst;
    int i;
    int length;

    func_020945f4(data_ov004_02293c30->key, 0, 0x10);
    length = func_ov004_02200740(key, 0x20);
    switch (length) {
    case 0:
    case 10:
    case 26:
    case 32:
        data_ov004_02293c30->isAscii = 0;
        dst = data_ov004_02293c30->key;
        for (i = 0; i < length; i += 2, dst++) {
            int high = func_ov004_021f7f88(key[i]);
            int low = func_ov004_021f7f88(key[i + 1]);
            *dst = (high << 4) + low;
        }
        break;
    default:
        data_ov004_02293c30->isAscii = 1;
        func_02094688(key, data_ov004_02293c30->key, 0x10);
        break;
    }

    switch (length) {
    case 0:
        data_ov004_02293c30->keyMode = 0;
        break;
    case 5:
    case 10:
        data_ov004_02293c30->keyMode = 1;
        break;
    case 13:
    case 26:
        data_ov004_02293c30->keyMode = 2;
        break;
    default:
        data_ov004_02293c30->keyMode = 3;
        break;
    }
}
