#include "ov004_wifi.h"

#define MENU_ENTRIES 4

extern s8 data_ov004_0229399c;      /* entry the cursor is on */
extern s8 data_ov004_02293998;      /* entry it goes back to when it leaves the first one */
extern u8 data_ov004_022939a0;      /* whether an entry was chosen */
extern const s8 data_ov004_02209548[];      /* by language: place of the number in the message */
/* The members by their own symbols: check_references.py refuses base + offset. */
/* Where the frame is drawn: left, top, right and bottom. */
extern const UiRectColumn data_ov004_022095c8[2][MENU_ENTRIES];
extern const UiRectColumn data_ov004_022095ca[2][MENU_ENTRIES];
extern const UiRectColumn data_ov004_022095cc[2][MENU_ENTRIES];
extern const UiRectColumn data_ov004_022095ce[2][MENU_ENTRIES];

/* Loads the menu's pictures. */
extern void func_ov004_021f550c(void);
extern void func_ov004_021f54b0(void);

/* Sets up the main menu. */
void func_ov004_021f5600(void) {
    WifiProfile *profile = func_ov004_021f88a0();

    data_ov004_022939a0 = FALSE;
    if (data_ov004_02293998 == 0) {
        data_ov004_02293998 = 1;
    }
    if (func_ov004_021e76bc()) {
        if (data_ov004_0229399c == 2) {
            data_ov004_0229399c = 0;
        }
        if (data_ov004_02293998 == 2) {
            data_ov004_02293998 = 1;
        }
    }
    func_ov004_021f550c();
    func_ov004_021e3c34();
    func_ov004_021e3620(50, data_ov004_02209548[func_ov004_021e76bc()], profile->slot + 1);
    func_ov004_021e38ac(1);
    func_ov004_021e39e4(data_ov004_022095c8[func_ov004_021e7684(1)][data_ov004_0229399c][0],
                        data_ov004_022095cc[func_ov004_021e7684(1)][data_ov004_0229399c][0],
                        data_ov004_022095ca[func_ov004_021e7684(1)][data_ov004_0229399c][0],
                        data_ov004_022095ce[func_ov004_021e7684(1)][data_ov004_0229399c][0]);
    func_ov004_021e7744(func_ov004_021f54b0);
}
