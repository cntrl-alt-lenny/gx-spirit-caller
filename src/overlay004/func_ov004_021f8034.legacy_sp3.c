typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    u8 unused00[0xe7];
    u8 status;
    u8 unusedE8[7];
    u8 active;
    u8 owner[14];
    u16 crc;
} SettingsPage;

typedef struct {
    SettingsPage pages[4];
    u8 unused400[0xf8];
    u16 crcTable[0x100];
} WirelessSettings;

extern WirelessSettings *data_ov004_02293c30;
extern void func_020945f4(void *, u8, unsigned int);
extern int func_020a6720(int a, int b, int c);
extern void *func_ov004_021ff9a0(int size, int alignment);
extern int func_02044424(char *dst, int *flags, void *arg);
extern void func_ov004_021ff92c(void **ptr);

void func_ov004_021f8034(int index) {
    int flags[4];
    void *work;
    int i;
    u8 status = data_ov004_02293c30->pages[index].status;
    int mask = 1 << index;
    int active = 0;

    func_020945f4(flags, 0, sizeof(flags));
    flags[index] = 1;
    if (index <= 2) {
        if (data_ov004_02293c30->pages[0].active & mask) {
            active = 1;
        }
        if (status == 0xff && active) {
            data_ov004_02293c30->pages[0].active &= ~mask;
            data_ov004_02293c30->pages[1].active &= ~mask;
            flags[0] = flags[1] = 1;
        } else if (status != 0xff && !active) {
            data_ov004_02293c30->pages[0].active |= mask;
            data_ov004_02293c30->pages[1].active |= mask;
            flags[0] = flags[1] = 1;
        }
    }

    for (i = 0; i < 4; i++) {
        if (flags[i]) {
            data_ov004_02293c30->pages[i].crc = func_020a6720(
                (int)data_ov004_02293c30->crcTable, (int)&data_ov004_02293c30->pages[i], 0xfe);
        }
    }

    work = func_ov004_021ff9a0(0x100, 0x20);
    func_02044424((char *)data_ov004_02293c30, flags, work);
    func_ov004_021ff92c(&work);
}
