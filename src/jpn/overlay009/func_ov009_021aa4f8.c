extern void func_020060f4(int *, int *);
extern void func_0200612c(int *, int *);
extern unsigned int func_02006160(void);
extern void PlayerTitle_Unlock(int);
extern void func_0202ba40(int, int);
extern int func_0202bbbc(int, int);
extern int func_020371b8(int, int, int, int);
extern int func_ov009_021aa3c8(int *, int);
extern int func_ov009_021ab758(void *);
extern char data_02104acc[];
typedef struct { char pad[0xa60]; int balance; } SaveData;
extern SaveData data_02104e6c;
extern char data_ov009_021adb20[];
extern int data_ov009_021adb74;
/* Both counters are reloaded after their stores in the original. */
typedef struct { unsigned short value; } Counter;
extern char data_021066cc[];
extern char data_021066ca[];
int func_ov009_021aa4f8(int *o) {
    int x, y;
    int top = (192 - o[7]) / 2 - 8;
    int distance = o[7] + (192 - o[7]) / 2 - 8;
    unsigned short keys = *(unsigned short *)(data_02104acc + 0x54);
    switch (o[3]) {
    case 0:
        o[9]++;
        *(volatile unsigned int *)0x04001010 = ((o[7] - distance * o[9] / 8) << 16) & 0x01ff0000;
        *(volatile unsigned int *)0x04001014 = ((o[7] - distance * o[9] / 8) << 16) & 0x01ff0000;
        if (o[9] >= 8) o[3] = 1;
        break;
    case 1:
        if (keys != 0) {
            switch (o[2]) {
            case 0:
                if (keys & 3) {
                    o[0] = 0;
                    o[3] = 2;
                    func_020371b8(0x3a, -1, 0, 1);
                }
                break;
            case 1:
                if (keys & 1) {
                    func_020371b8(0x3a, -1, 0, 1);
                    o[0] = 1 - o[6];
                    o[3] = 2;
                    if (o[0] != 0) {
                        data_02104e6c.balance -= data_ov009_021adb74;
                        func_0202ba40(func_ov009_021ab758(data_ov009_021adb20), 1);
                        func_0202bbbc(func_ov009_021ab758(data_ov009_021adb20), 1);
                        { unsigned short *counter = (unsigned short *)data_021066cc; unsigned short count = *counter + 1; *counter = count; }
                        if ((*(unsigned short *)data_021066cc) >= 10) PlayerTitle_Unlock(2);
                        { unsigned short *counter = (unsigned short *)data_021066ca; unsigned short count = *counter + data_ov009_021adb74; *counter = count; }
                        if ((*(unsigned short *)data_021066ca) >= 10000) PlayerTitle_Unlock(3);
                    }
                } else if (keys & 2) {
                    func_020371b8(0x43, -1, 0, 1);
                    o[6] = 1;
                    o[0] = 1 - o[6];
                    o[3] = 2;
                } else if (keys & 0x30) {
                    func_020371b8(0x38, -1, 0, 1);
                    o[6] = 1 - o[6];
                }
                break;
            }
        } else {
            switch (o[2]) {
            case 0: {
                int row = o[8] + top + 5;
                func_0200612c(&x, &y);
                if (x >= 0x68 && y >= row && x < 0x98 && y < row + 18)
                    o[5] = 1;
                else o[5] = 0;
                if (func_02006160() != 0 && o[5] != 0) {
                    func_020371b8(0x3a, -1, 0, 1);
                    o[0] = 0;
                    o[3] = 2;
                }
                break;
            }
            case 1: {
                int row = o[8] + top + 5;
                func_020060f4(&x, &y);
                if (x >= 0x30 && y >= row && x < 0x60 && y < row + 18) {
                    o[5] = 1;
                    o[6] = 0;
                } else if (x >= 0xa0 && y >= row && x < 0xd0 && y < row + 18) {
                    o[5] = 1;
                    o[6] = 1;
                } else o[5] = 0;
                if (func_02006160() != 0 && o[5] != 0) {
                    func_020371b8(0x3a, -1, 0, 1);
                    o[0] = 1 - o[6];
                    o[3] = 2;
                    if (o[0] != 0) {
                        data_02104e6c.balance -= data_ov009_021adb74;
                        func_0202ba40(func_ov009_021ab758(data_ov009_021adb20), 1);
                        func_0202bbbc(func_ov009_021ab758(data_ov009_021adb20), 1);
                        { unsigned short *counter = (unsigned short *)data_021066cc; unsigned short count = *counter + 1; *counter = count; }
                        if ((*(unsigned short *)data_021066cc) >= 10) PlayerTitle_Unlock(2);
                        { unsigned short *counter = (unsigned short *)data_021066ca; unsigned short count = *counter + data_ov009_021adb74; *counter = count; }
                        if ((*(unsigned short *)data_021066ca) >= 10000) PlayerTitle_Unlock(3);
                    }
                }
                break;
            }
            case 2:
                if (o[1] != 0) o[3] = 2;
                break;
            }
        }
        break;
    case 2:
        o[9]--;
        *(volatile unsigned int *)0x04001010 = ((o[7] - distance * o[9] / 8) << 16) & 0x01ff0000;
        *(volatile unsigned int *)0x04001014 = ((o[7] - distance * o[9] / 8) << 16) & 0x01ff0000;
        if (o[9] <= 0) {
            if (o[2] == 1 && o[0] == 1) {
                func_ov009_021aa3c8(o, 3);
                return 0;
            }
            o[3] = 0;
            o[9] = 0;
            return 1;
        }
        break;
    }
    return 0;
}







