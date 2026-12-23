typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u8 unk_0[0x204];
    unsigned int timeout;
    u8 unk_208[0x440];
    u16 sequence;
    u8 unk_64a[0x406];
    u8 myInfo[0x40];
    u8 state;
    u8 prevState;
    u8 id;
    u8 connected;
    u8 unk_a94[0x10];
    void *info;
    u8 unk_aa8[0x20];
    int unk_ac8;
} ShareWork;

extern ShareWork *data_ov004_02293c6c;

extern void func_ov004_021fc2d4(int value);
extern u16 func_0209e124(void);
extern void func_02094688(void *src, void *dst, int size);

void func_ov004_021fda38(void) {
    func_ov004_021fc2d4(data_ov004_02293c6c->unk_ac8);
    data_ov004_02293c6c->state = 1;
    data_ov004_02293c6c->sequence = func_0209e124();
    func_02094688(data_ov004_02293c6c->info, data_ov004_02293c6c->myInfo, 0x40);
    data_ov004_02293c6c->connected = 0;
    data_ov004_02293c6c->timeout = 0;
    data_ov004_02293c6c->sequence++;
}
