typedef struct {
    unsigned char unk_000[0x40];
    unsigned char ssid[0x20];
    unsigned char unk_060[0x20];
    unsigned char key[4][0x10];
    unsigned char unk_0c0[0x26];
    unsigned char wepMode : 2;
    unsigned char wepNotation : 6;
    unsigned char unk_0e7;
    unsigned char unk_0e8[8];
    unsigned char unk_0f0[4];
    unsigned char unk_0f4;
    unsigned char unk_0f5;
    unsigned char unk_0f6;
} Setting;

typedef struct {
    unsigned char unk_000[0x400];
    Setting setting;
} Work;

typedef struct {
    unsigned char ssid[0x20];
    int type;
    int unk_24;
    unsigned char key[4][0x20];
} Source;

extern Work *data_ov004_02293c30;
extern void func_020945f4(void *dst, int value, int size);
extern void func_02094688(const void *src, void *dst, int size);
extern void func_ov004_021f84d8(void);

void func_ov004_021f83c0(Source *src)
{
    Setting *s = &data_ov004_02293c30->setting;
    int size;
    int i;

    func_020945f4(s, 0, 0xef);
    func_02094688(src, s->ssid, 0x20);
    switch (src->type) {
    case 1:
        s->wepMode = 1;
        size = 5;
        break;
    case 2:
        s->wepMode = 2;
        size = 0xd;
        break;
    case 3:
        s->wepMode = 3;
        size = 0x10;
        break;
    default:
        s->wepMode = 0;
        size = 0;
        break;
    }
    s->wepNotation = 0;
    for (i = 0; i < 4; i++) {
        func_02094688(src->key[i], s->key[i], size);
    }
    s->unk_0e7 = 2;
    func_020945f4(s->unk_0f0, 0, 4);
    s->unk_0f5 = 1;
    s->unk_0f6 = 1;
    func_ov004_021f84d8();
}
