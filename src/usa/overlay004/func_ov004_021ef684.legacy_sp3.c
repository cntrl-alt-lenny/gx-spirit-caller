#include "ov004_wifi.h"

typedef void (*DigitReader)(u8 *digits);

/* Reads the current value of each purpose. */
typedef struct {
    DigitReader read[DIGITS_PURPOSES];
} DigitReaders;

typedef struct {
    u8 number[DIGITS_PURPOSES];
} DigitMessages;

extern const DigitReaders data_ov004_02209330;
extern const DigitMessages data_ov004_02209314;
extern const u8 data_ov004_0220aad0[];          /* "  0" */

/* Sets up the screen on which an address is typed. */
void func_ov004_021ef684(void) {
    DigitReaders readers = data_ov004_02209330;
    DigitMessages messages = data_ov004_02209314;
    int purpose;

    data_ov004_0229395c = func_ov004_021ff71c(sizeof(DigitScreen), 4);
    func_ov004_021e76cc(&purpose, 0);
    readers.read[purpose](data_ov004_0229395c->digits);
    if (func_020a734c(data_ov004_0229395c->digits, data_ov004_0220aad0, 3) != 0) {
        data_ov004_0229395c->position = 3;
    } else {
        func_02094500(data_ov004_0229395c->digits, 0, DIGITS_COUNT);
        data_ov004_0229395c->position = 0;
    }
    func_ov004_021ef5ac();
    func_ov004_021e3c54(purpose + 11);
    func_ov004_021e3620(messages.number[purpose], -1, 0);
    func_ov004_021e38ac(2);
    data_ov004_0229395c->canvas = func_ov004_021fef2c(0, 0);
    data_ov004_0229395c->cursor = func_ov004_021fe590(0, 0x3f);
    data_ov004_0229395c->cursor->attr2 =
        data_ov004_0229395c->cursor->attr2 & ~UI_OAM_PRIORITY_MASK | 3 << UI_OAM_PRIORITY_SHIFT;
    func_ov004_021eed94();
    func_ov004_021eedf4();
    func_ov004_021e7744(func_ov004_021ef550);
}
