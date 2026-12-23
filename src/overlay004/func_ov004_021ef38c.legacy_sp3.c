typedef unsigned char u8;
typedef unsigned short u16;

typedef struct {
    unsigned int position;
    u16 tile : 10;
    u16 priority : 2;
    u16 palette : 4;
} Sprite;

typedef struct {
    void *background;
    Sprite *cursor;
    u8 digits[12];
    u8 octet;
    u8 result;
} AddressEntry;

extern AddressEntry *data_ov004_02293bbc;
extern void func_020945f4(void *, u8, unsigned int);
extern void func_ov004_021e7274(u8);
extern void func_ov004_021e7288(u8);
extern void func_ov004_021e729c(u8);
extern u8 func_ov004_021e72b0(void);
extern void func_ov004_021e7958(void (*)(void));
extern int func_ov004_021eece8(void);
extern void func_ov004_021eee4c(void);
extern void func_ov004_021eeff4(void);
extern void func_ov004_021ef054(void);
extern void func_ov004_021ef2c8(void);
extern int func_ov004_021ef2f0(int);
extern void func_ov004_021f8be8(int);

void func_ov004_021ef38c(void) {
    int key = func_ov004_021e72b0();
    u8 *digits;
    int offset;

    switch (key) {
    case 0:
        return;
    case 0x10:
        if (data_ov004_02293bbc->octet == 0 && data_ov004_02293bbc->digits[2] == 0) {
            break;
        }
        func_ov004_021f8be8(3);
        if (data_ov004_02293bbc->digits[data_ov004_02293bbc->octet * 3 + 2] == 0) {
            data_ov004_02293bbc->octet--;
        }
        func_020945f4(&data_ov004_02293bbc->digits[data_ov004_02293bbc->octet * 3], 0, 3);
        if (data_ov004_02293bbc->octet == 0 && data_ov004_02293bbc->digits[2] == 0) {
            func_ov004_021e729c(0);
        }
        func_ov004_021e7288(1);
        func_ov004_021e7274(0);
        break;
    case 0x11:
        if (data_ov004_02293bbc->octet < 3U &&
            data_ov004_02293bbc->digits[data_ov004_02293bbc->octet * 3 + 2] != 0) {
            func_ov004_021f8be8(1);
            data_ov004_02293bbc->octet++;
            func_ov004_021e7274(0);
        }
        break;
    case 0x12:
        data_ov004_02293bbc->result = 0;
        func_ov004_021f8be8(7);
        func_ov004_021e7958(func_ov004_021ef2c8);
        return;
    case 0x13:
        if (func_ov004_021eece8() != 0) {
            func_ov004_021f8be8(6);
            data_ov004_02293bbc->result = 1;
        } else {
            data_ov004_02293bbc->result = 2;
            func_ov004_021f8be8(9);
        }
        data_ov004_02293bbc->octet = 3;
        data_ov004_02293bbc->cursor->position = (data_ov004_02293bbc->cursor->position & 0xc1fffcff) | 0x200;
        func_ov004_021eeff4();
        func_ov004_021eee4c();
        func_ov004_021e7958(func_ov004_021ef2c8);
        return;
    default:
        if (data_ov004_02293bbc->octet == 3 && func_ov004_021ef2f0(26) != 0) {
            break;
        }
        func_ov004_021f8be8(1);
        digits = data_ov004_02293bbc->digits;
        offset = data_ov004_02293bbc->octet * 3;
        if (digits[offset + 2] == 0) {
            digits[offset + 2] = key;
        } else if (digits[offset + 1] == 0) {
            digits[offset + 1] = digits[offset + 2];
            digits[offset + 2] = key;
            if (func_ov004_021ef2f0(26) != 0 && data_ov004_02293bbc->octet < 3U) {
                data_ov004_02293bbc->octet++;
            }
        } else {
            digits[offset] = digits[offset + 1];
            digits[offset + 1] = digits[offset + 2];
            digits[offset + 2] = key;
            if (data_ov004_02293bbc->octet < 3U) {
                data_ov004_02293bbc->octet++;
            }
        }
        func_ov004_021e729c(1);
        if (data_ov004_02293bbc->octet < 3U) {
            func_ov004_021e7274(1);
        } else {
            func_ov004_021e7274(0);
        }
        if (data_ov004_02293bbc->octet == 3 && func_ov004_021ef2f0(26) != 0) {
            func_ov004_021e7288(0);
        }
        break;
    }
    func_ov004_021ef054();
    func_ov004_021eeff4();
}
