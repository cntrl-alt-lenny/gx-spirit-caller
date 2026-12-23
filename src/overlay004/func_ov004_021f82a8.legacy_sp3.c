typedef struct {
    unsigned char unk_000[0x40];
    unsigned char unk_040[0x20];
    unsigned char unk_060[0x20];
    unsigned char unk_080[0x10];
    unsigned char unk_090[0x10];
    unsigned char unk_0a0[0x10];
    unsigned char unk_0b0[0x10];
    unsigned char unk_0c0[0x11];
    unsigned char unk_0d1[5];
    unsigned char unk_0d6[5];
    unsigned char unk_0db[5];
    unsigned char unk_0e0[6];
    unsigned char unk_0e6_0 : 2;
    unsigned char unk_0e6_2 : 6;
    unsigned char unk_0e7;
    unsigned char unk_0e8[8];
    unsigned char unk_0f0[4];
    unsigned char unk_0f4;
    unsigned char unk_0f5;
    unsigned char unk_0f6;
} WifiSettings;

typedef struct {
    unsigned char unk_000[0x400];
    WifiSettings settings;
} WifiWork;

typedef struct {
    unsigned char unk_00[6];
    unsigned char unk_06[6];
    unsigned char unk_0c[6];
    unsigned char unk_12[6];
    unsigned char unk_18[0x21];
    unsigned char unk_39[0xe];
    unsigned char unk_47[0xe];
    unsigned char unk_55[0xe];
    unsigned char unk_63[0xe];
    unsigned char unk_71[0x21];
} WifiInput;

extern WifiWork *data_ov004_02293c30;
extern void func_020945f4(void *dst, int val, int size);
extern void func_02094688(const void *src, void *dst, int size);
extern void func_ov004_021f84d8(void);

void func_ov004_021f82a8(WifiInput *src)
{
    WifiSettings *s = &data_ov004_02293c30->settings;

    func_020945f4(s, 0, 0xef);
    func_02094688(src->unk_00, s->unk_0d1, 5);
    func_02094688(src->unk_06, s->unk_0d6, 5);
    func_02094688(src->unk_0c, s->unk_0db, 5);
    func_02094688(src->unk_12, s->unk_0e0, 5);
    func_02094688(src->unk_18, s->unk_060, 0x20);
    func_02094688(src->unk_39, s->unk_080, 0xd);
    func_02094688(src->unk_47, s->unk_090, 0xd);
    func_02094688(src->unk_55, s->unk_0a0, 0xd);
    func_02094688(src->unk_63, s->unk_0b0, 0xd);
    func_02094688(src->unk_71, s->unk_040, 0x20);
    s->unk_0e6_0 = 2;
    s->unk_0e6_2 = 0;
    s->unk_0e7 = 1;
    func_020945f4(s->unk_0f0, 0, 4);
    s->unk_0f5 = 1;
    s->unk_0f6 = 1;
    func_ov004_021f84d8();
}
