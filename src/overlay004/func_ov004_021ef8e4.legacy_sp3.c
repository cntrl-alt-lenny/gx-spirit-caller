#include "ov004_setup_digits.h"

typedef void (*DigitReader)(u8 *digits);

/* Reads the current value of each purpose. */
typedef struct {
    DigitReader read[DIGITS_PURPOSES];
} DigitReaders;

typedef struct {
    u8 number[DIGITS_PURPOSES];
} DigitMessages;

extern const DigitReaders data_ov004_02209590;
extern const DigitMessages data_ov004_02209574;
extern const u8 data_ov004_0220ad30[];          /* "  0" */

extern void func_020945f4(void *start, int value, u32 size);

extern void func_ov004_021ef80c(void);
/* Loads a picture for the top screen. */
extern void func_ov004_021e3e68(int picture);
extern void func_ov004_021e3ac0(int mode);
extern void func_ov004_021eeff4(void);
extern void func_ov004_021ef054(void);
extern void func_ov004_021ef7b0(void);

/* Sets up the screen on which an address is typed. */
void func_ov004_021ef8e4(void) {
    DigitReaders readers = data_ov004_02209590;
    DigitMessages messages = data_ov004_02209574;
    int purpose;

    data_ov004_02293bbc = func_ov004_021ff97c(sizeof(DigitScreen), 4);
    func_ov004_021e78e0(&purpose, 0);
    readers.read[purpose](data_ov004_02293bbc->digits);
    if (func_020a7440(data_ov004_02293bbc->digits, data_ov004_0220ad30, 3) != 0) {
        data_ov004_02293bbc->position = 3;
    } else {
        func_020945f4(data_ov004_02293bbc->digits, 0, DIGITS_COUNT);
        data_ov004_02293bbc->position = 0;
    }
    func_ov004_021ef80c();
    func_ov004_021e3e68(purpose + 11);
    func_ov004_021e3834(messages.number[purpose], -1, 0);
    func_ov004_021e3ac0(2);
    data_ov004_02293bbc->canvas = func_ov004_021ff18c(0, 0);
    data_ov004_02293bbc->cursor = func_ov004_021fe7f0(0, 0x3f);
    data_ov004_02293bbc->cursor->attr2 =
        data_ov004_02293bbc->cursor->attr2 & ~UI_OAM_PRIORITY_MASK | 3 << UI_OAM_PRIORITY_SHIFT;
    func_ov004_021eeff4();
    func_ov004_021ef054();
    func_ov004_021e7958(func_ov004_021ef7b0);
}
