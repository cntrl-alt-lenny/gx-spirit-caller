#include "ov004_setup_profile.h"
#include "ov004_setup_slots.h"

extern const s8 data_ov004_022096fc[];

/* The button bar's result, -1 while no button was pressed. */
extern int func_ov004_021e36b0(void);
extern void func_ov004_021e367c(int result);
extern void func_ov004_021e3620(void);
extern int func_ov004_021e78b8(void);
extern int func_ov004_021e78d0(void);
extern void func_ov004_021f42b4(void);
extern void func_ov004_021f4540(void);
/* Opens a yes-or-no question. */
extern void func_ov004_021fa898(int message, int answer, int sound, int number, int digit);

extern void func_ov004_021e8698(void);
extern void func_ov004_021f43c8(void);
extern void func_ov004_021f4ad8(void);

/* Acts on what was chosen on the list of connections. */
void func_ov004_021f4b1c(void) {
    switch (func_ov004_021e36b0()) {
    case 0:
        switch (func_ov004_021e78b8()) {
        case 0:
            func_ov004_021f8be8(7);
            data_ov004_02293bf4->outcome = 2;
            break;
        case 1:
            func_ov004_021e3620();
            func_ov004_021e7958(func_ov004_021e8698);
            return;
        }
        break;
    case 1:
        data_ov004_02293bf4->outcome = 1;
        if (data_ov004_02293bf0 >= SLOT_CURSOR_ERASE) {
            int slot = data_ov004_02293bf0 - SLOT_CURSOR_ERASE;

            if (func_ov004_021f86a8(slot) == PROFILE_EMPTY) {
                func_ov004_021f8be8(9);
                func_ov004_021e367c(-1);
                return;
            }
            func_ov004_021f8be8(6);
            func_ov004_021fa898(0x46, 0, 1, data_ov004_022096fc[func_ov004_021e78d0()], slot + 1);
            func_ov004_021f4540();
            func_ov004_021e3620();
            func_ov004_021e7958(func_ov004_021f43c8);
            return;
        }
        if (data_ov004_02293bf0 <= 2) {
            func_ov004_021f85c0(data_ov004_02293bf0);
        }
        func_ov004_021f8be8(6);
        func_ov004_021f42b4();
        break;
    default:
        return;
    }
    func_ov004_021e7958(func_ov004_021f4ad8);
}
