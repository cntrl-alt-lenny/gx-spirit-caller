#include "ov004_wifi.h"

#define REG_DISPCNT (*(volatile u32 *)0x04000000)
#define DISPCNT_WINDOWS 0xe000
#define DISPCNT_WINDOWS_SHIFT 13
#define BOTH_WINDOWS 3

#define ALL_LAYERS 0x1f
#define DIALOG_LAYOUTS 5
#define DIALOG_TASK_PRIORITY 120
#define TEXT_COLOR 2
#define OUTSIDE_X 256               /* right of the screen */

/* The parts the hardware's windows divide a display into. */
enum {
    WINDOW_FIRST,
    WINDOW_SECOND,
    WINDOW_SPRITES,
    WINDOW_OUTSIDE
};

typedef struct {
    u8 dimmed[DIALOG_LAYOUTS + 1];
} DialogDims;

extern const DialogDims data_ov004_0220971c;                /* the second window dims too */
extern const u8 data_ov004_0220970c[DIALOG_LAYOUTS];          /* cells of the window */
extern const u8 data_ov004_02209714[DIALOG_LAYOUTS];          /* number of buttons */
extern const u8 data_ov004_02209744[][DIALOG_BUTTONS];      /* cells of the buttons */
extern const UiPoint data_ov004_02209764[DIALOG_LAYOUTS];     /* size of the text */
/* Its height by its own symbol: check_references.py refuses base + offset. */
extern const UiPointColumn data_ov004_02209766[DIALOG_LAYOUTS];
extern const UiRect data_ov004_02209724;                    /* the second window */

/* Layers seen in a part of the display, and whether the colour effect works there. */
extern void func_ov004_021ff308(int display, u32 part, int layers, BOOL effect);

/* Makes the dialog below the screen and starts to slide it in. */
void func_ov004_021fa638(int message, int layout, BOOL dims, int index, int digit) {
    DialogDims dimmed = data_ov004_0220971c;
    const u16 *text = func_ov004_021e7cb4(data_ov004_022938fc, message, index, digit);
    int tiles;
    int i;

    data_ov004_022939e4 = func_ov004_021ff71c(sizeof(Dialog), 4);
    data_ov004_022939e4->layout = layout;
    data_ov004_022939e4->selected = DIALOG_OPENING;
    data_ov004_022939e4->dims = dims;
    func_0208e2f4(UI_REG_BLDCNT, ALL_LAYERS, 0);
    data_ov004_022939e4->panel = func_ov004_021fe548(0, data_ov004_0220970c[layout], 0);
    func_ov004_021fdfc4(data_ov004_022939e4->panel, -1, OUTSIDE_X, 0);
    func_ov004_021fdf50(data_ov004_022939e4->panel, -1, 0);
    for (i = 0; i < data_ov004_02209714[layout]; i++) {
        data_ov004_022939e4->buttons[i] =
            func_ov004_021fe548(0, data_ov004_02209744[layout][i], 0);
        func_ov004_021fdfc4(data_ov004_022939e4->buttons[i], -1, OUTSIDE_X, 0);
        func_ov004_021fdf50(data_ov004_022939e4->buttons[i], -1, 0);
    }
    data_ov004_022939e4->canvas = func_ov004_021ff0e0(0, 32, 12, 1, &tiles, 0);
    data_ov004_022939e4->label = func_ov004_021fe2b0(0, tiles, 0);
    func_ov004_021fec2c(data_ov004_022939e4->canvas, 0, 0, data_ov004_02209764[layout].x,
                        data_ov004_02209766[layout][0], TEXT_COLOR, func_ov004_021e3710(), text);
    func_ov004_021feb7c(data_ov004_022939e4->canvas, OUTSIDE_X, 0, data_ov004_022939e4->label, 0);
    func_ov004_021ff308(0, WINDOW_FIRST, ALL_LAYERS, FALSE);
    func_ov004_021ff308(0, WINDOW_SECOND, ALL_LAYERS, dimmed.dimmed[data_ov004_022939e4->layout]);
    func_ov004_021ff308(0, WINDOW_OUTSIDE, ALL_LAYERS, TRUE);
    func_ov004_021ff474(0, 1, &data_ov004_02209724);
    func_ov004_021fa0f4(UI_SCREEN_HEIGHT);
    REG_DISPCNT = REG_DISPCNT & ~DISPCNT_WINDOWS | BOTH_WINDOWS << DISPCNT_WINDOWS_SHIFT;
    if (dims) {
        data_ov004_022939e4->task =
            func_ov004_02200900(1, func_ov004_021fa55c, 0, DIALOG_TASK_PRIORITY);
    } else {
        data_ov004_022939e4->task =
            func_ov004_02200900(1, func_ov004_021fa478, 0, DIALOG_TASK_PRIORITY);
    }
}
