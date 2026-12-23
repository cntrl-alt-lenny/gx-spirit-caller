#include "ov004_setup_profile.h"

#define MENU_ENTRIES 4

extern s8 data_ov004_02293bfc;      /* entry the cursor is on */
extern s8 data_ov004_02293bf8;      /* entry it goes back to when it leaves the first one */
extern u8 data_ov004_02293c00;      /* whether an entry was chosen */
extern const s8 data_ov004_022097a8[];      /* by language: place of the number in the message */
/* Where the frame is drawn: left, top, right and bottom. */
extern const UiRectColumn data_ov004_02209828[2][MENU_ENTRIES];
extern const UiRectColumn data_ov004_0220982a[2][MENU_ENTRIES];
extern const UiRectColumn data_ov004_0220982c[2][MENU_ENTRIES];
extern const UiRectColumn data_ov004_0220982e[2][MENU_ENTRIES];

/* The language, 0 for Japanese. */
extern int func_ov004_021e78d0(void);
/* Whether bit `flag` of the program's mode is set. */
extern BOOL func_ov004_021e7898(int flag);
/* Shows the picture of the profile's number on the top screen. */
extern void func_ov004_021e3e48(void);
extern void func_ov004_021e3ac0(int mode);
/* Places the frame's four corners. */
extern void func_ov004_021e3bf8(int left, int right, int top, int bottom);
/* Loads the menu's pictures. */
extern void func_ov004_021f576c(void);
extern void func_ov004_021f5710(void);

/* Sets up the main menu. */
void func_ov004_021f5860(void) {
    WifiProfile *profile = func_ov004_021f8b00();

    data_ov004_02293c00 = FALSE;
    if (data_ov004_02293bf8 == 0) {
        data_ov004_02293bf8 = 1;
    }
    if (func_ov004_021e78d0()) {
        if (data_ov004_02293bfc == 2) {
            data_ov004_02293bfc = 0;
        }
        if (data_ov004_02293bf8 == 2) {
            data_ov004_02293bf8 = 1;
        }
    }
    func_ov004_021f576c();
    func_ov004_021e3e48();
    func_ov004_021e3834(50, data_ov004_022097a8[func_ov004_021e78d0()], profile->slot + 1);
    func_ov004_021e3ac0(1);
    func_ov004_021e3bf8(data_ov004_02209828[func_ov004_021e7898(1)][data_ov004_02293bfc][0],
                        data_ov004_0220982c[func_ov004_021e7898(1)][data_ov004_02293bfc][0],
                        data_ov004_0220982a[func_ov004_021e7898(1)][data_ov004_02293bfc][0],
                        data_ov004_0220982e[func_ov004_021e7898(1)][data_ov004_02293bfc][0]);
    func_ov004_021e7958(func_ov004_021f5710);
}
