/* func_ov004_021f158c: draw one line of the manual connection settings: the
 * network name, the WEP key as asterisks, or one of the addresses. Addresses
 * that are obtained automatically are left blank. */

typedef unsigned char u8;

typedef struct {
    u8 unk_00[0x40];
    char ssid[0x80];
    u8 ip[4];
    u8 gateway[4];
    u8 dns1[4];
    u8 dns2[4];
    u8 unk_d0[0x16];
    u8 wepMode : 2;
    u8 wepFormat : 6;
    u8 unk_e7[9];
    u8 netmask[4];
    u8 unk_f4;
    u8 autoIp;
    u8 autoDns;
} ConnectionSettings;

extern void func_020945f4(void *dst, int value, int size);
extern int func_020a73d4(int dst, int value, int size);
extern void func_ov004_021f109c(u8 *address, int row);
extern void func_ov004_021f1124(char *text, int row);
extern ConnectionSettings *func_ov004_021f8b00(void);

void func_ov004_021f158c(int item, int row) {
    ConnectionSettings *settings = func_ov004_021f8b00();

    switch (item) {
    case 0:
        func_ov004_021f1124(settings->ssid, row);
        break;
    case 1: {
        char stars[0x21];
        int length;

        switch (settings->wepMode) {
        case 0:
            return;
        case 1:
            length = 10;
            break;
        case 2:
            length = 26;
            break;
        case 3:
            length = 32;
            break;
        }
        if (settings->wepFormat == 1) {
            length /= 2;
        }
        func_020945f4(stars, 0, sizeof(stars));
        func_020a73d4((int)stars, '*', length);
        func_ov004_021f1124(stars, row);
        break;
    }
    case 3:
        if (settings->autoIp) {
            return;
        }
        func_ov004_021f109c(settings->ip, row);
        break;
    case 4:
        if (settings->autoIp) {
            return;
        }
        func_ov004_021f109c(settings->netmask, row);
        break;
    case 5:
        if (settings->autoIp) {
            return;
        }
        func_ov004_021f109c(settings->gateway, row);
        break;
    case 7:
        if (settings->autoDns) {
            return;
        }
        func_ov004_021f109c(settings->dns1, row);
        break;
    case 8:
        if (settings->autoDns) {
            return;
        }
        func_ov004_021f109c(settings->dns2, row);
        break;
    }
}
