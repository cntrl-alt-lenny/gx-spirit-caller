#include "ov004_setup_ui.h"

#define BAR_BUTTONS 2
#define BAR_NONE (-1)

/* The buttons along the bottom of a screen. */
typedef struct {
    UiSprite *buttons[4];
    UiTask *task;
    u8 reserved14[2];
    s8 result;
    u8 layout;
    u8 locked;
    u8 active;
} ButtonBar;

extern ButtonBar *data_ov004_02293ac8;
extern const u8 data_ov004_02208f70[];                      /* buttons in each layout */
extern const u8 data_ov004_02208f90[][BAR_BUTTONS];         /* place of each button */
extern const u8 data_ov004_02208f80[][BAR_BUTTONS];         /* its cell; the next is it pressed */
extern const UiPoint data_ov004_02208f78[BAR_BUTTONS];      /* corner of each place */
extern const UiPointColumn data_ov004_02208f7a[BAR_BUTTONS]; /* its y */
extern const UiPoint data_ov004_02208f6c;                   /* size of a button */

extern void func_ov004_021e3128(UiTask *task, void *arg);

/* Looks for a button of the bar touched with the stylus. */
void func_ov004_021e3314(void) {
    UiRect rect;
    int count = data_ov004_02208f70[data_ov004_02293ac8->layout];
    int i;

    if (!data_ov004_02293ac8->locked) {
        if (data_ov004_02293ac8->result != BAR_NONE) {
            return;
        }
        for (i = 0; i < count; i++) {
            func_ov004_021ff510(
                &data_ov004_02208f78[data_ov004_02208f90[data_ov004_02293ac8->layout][i]],
                &data_ov004_02208f6c, &rect);
            if (func_ov004_021ffc50(&rect)) {
                int cell;

                if (data_ov004_02293ac8->task) {
                    break;
                }
                cell = data_ov004_02208f80[data_ov004_02293ac8->layout][i] + 1;
                func_ov004_021fe828(0, cell, func_ov004_021fe478(data_ov004_02293ac8->buttons[i], 0));
                func_ov004_021fe224(
                    data_ov004_02293ac8->buttons[i], -1,
                    data_ov004_02208f78[data_ov004_02208f90[data_ov004_02293ac8->layout][i]].x,
                    data_ov004_02208f7a[data_ov004_02208f90[data_ov004_02293ac8->layout][i]][0]);
                func_ov004_021fe1b0(data_ov004_02293ac8->buttons[i], -1, 1);
                data_ov004_02293ac8->task = func_ov004_02200b60(0, func_ov004_021e3128, 0, 0x6e);
                data_ov004_02293ac8->result = i;
                return;
            }
        }
    }
    data_ov004_02293ac8->result = BAR_NONE;
}
