typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    void *networks;
    u8 unused04[0x34];
    void *busy;
    u8 unused3c[0x15];
    u8 visibleCount;
    u8 selected;
    u8 count;
    u8 confirmed;
    u8 delay;
    u8 unused56;
    u8 disabled;
    u8 unused58;
    u8 errorPlayed;
} NetworkList;

extern u8 data_ov004_02293bac;
extern u16 data_ov004_02293bb0;
extern NetworkList *data_ov004_02293bb4;
extern void func_ov004_021ec958(void);
extern void func_ov004_021ecbe4(void);
extern void func_ov004_021ecd50(void *);
extern void func_ov004_021ed0f0(void);
extern void func_ov004_021f78e0(int);
extern void func_ov004_021f8be8(int);
extern void *func_ov004_02200b60(int, void (*)(void *), void *, unsigned int);

void func_ov004_021eca80(int direction) {
    int moved = 1;

    switch (data_ov004_02293bac) {
    case 0:
        if (direction == 1) {
            if (data_ov004_02293bb0 == 0) {
                data_ov004_02293bac = 4;
            } else {
                func_ov004_021f8be8(0x13);
                data_ov004_02293bb4->busy = func_ov004_02200b60(0, func_ov004_021ecd50, 0, 0x78);
                return;
            }
        } else if (data_ov004_02293bb4->visibleCount > 1) {
            data_ov004_02293bac++;
        } else {
            moved = 0;
        }
        break;
    case 1:
    case 2:
        if (direction == 1) {
            data_ov004_02293bac--;
        } else if (data_ov004_02293bb4->visibleCount > data_ov004_02293bac + 1) {
            data_ov004_02293bac++;
        } else {
            moved = 0;
        }
        break;
    case 3:
        if (direction == 1) {
            data_ov004_02293bac--;
        } else {
            func_ov004_021ec958();
            return;
        }
        break;
    case 4:
        if (direction == 1) {
            moved = 0;
        } else {
            data_ov004_02293bb0 = 0;
            data_ov004_02293bac = 0;
            func_ov004_021ed0f0();
            func_ov004_021f78e0(0);
        }
        break;
    }

    if (moved == 0) {
        if (data_ov004_02293bb4->errorPlayed == 0) {
            func_ov004_021f8be8(9);
            data_ov004_02293bb4->errorPlayed = 1;
        }
    } else {
        func_ov004_021f8be8(8);
        func_ov004_021ecbe4();
    }
}
