/* func_ov004_021e679c: button input for the on-screen number pad. The D-pad
 * moves the cursor, A presses the key under it (keys that are switched off
 * only make the error sound) and B deletes the last character. */

typedef signed char s8;
typedef unsigned char u8;

typedef struct {
    u8 unk_00[0x60];
    u8 pressed;
    u8 unk_61[2];
    s8 cursor;
    u8 unk_64[2];
    u8 canDelete;
    u8 canType;
    u8 canConfirm;
    u8 deleteHeld;
} NumberPad;

extern const u8 data_ov004_022092e0[];
extern const u8 data_ov004_022092e4[];
extern const u8 data_ov004_02209328[];
extern NumberPad *data_ov004_02293b20;

extern void func_ov004_021e62cc(int direction);
extern void func_ov004_021f8be8(int sound);
extern int func_ov004_021ffd28(int keys);
extern int func_ov004_021ffd4c(int keys);
extern int func_ov004_021ffd70(int keys);

void func_ov004_021e679c(void) {
    if (func_ov004_021ffd4c(0x20)) {
        func_ov004_021e62cc(0);
    }
    if (func_ov004_021ffd4c(0x40)) {
        func_ov004_021e62cc(1);
    }
    if (func_ov004_021ffd4c(0x10)) {
        func_ov004_021e62cc(2);
    }
    if (func_ov004_021ffd4c(0x80)) {
        func_ov004_021e62cc(3);
    }

    if (func_ov004_021ffd70(1)) {
        int key = data_ov004_02293b20->cursor;

        if (key < 10) {
            if (data_ov004_02293b20->canType) {
                data_ov004_02293b20->pressed = data_ov004_02209328[key];
                return;
            }
            func_ov004_021f8be8(9);
            return;
        }
        if (key - 10 < 2) {
            if ((key - 10 == 0 && !data_ov004_02293b20->canDelete) ||
                (key - 10 == 1 && !data_ov004_02293b20->canConfirm)) {
                func_ov004_021f8be8(9);
                return;
            }
            data_ov004_02293b20->pressed = data_ov004_022092e4[key - 10];
            return;
        }
        data_ov004_02293b20->pressed = data_ov004_022092e0[key - 12];
    }

    if (func_ov004_021ffd4c(2)) {
        if (!data_ov004_02293b20->canDelete) {
            if (data_ov004_02293b20->deleteHeld) {
                return;
            }
            func_ov004_021f8be8(9);
            data_ov004_02293b20->deleteHeld = 1;
            return;
        }
        data_ov004_02293b20->pressed = 0x10;
        return;
    }
    if (func_ov004_021ffd28(2)) {
        data_ov004_02293b20->deleteHeld = 0;
    }
}
