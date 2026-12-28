#include "../game/ov002_dialog.h"

static inline s32 isWide(Ov002DialogButton *button) {
    return button->label == 6 || button->label == 9;
}

static inline s32 isTall(Ov002DialogButton *button) {
    s32 tall = 0;
    u32 offset = button->label - 6;
    if (offset <= 9 && ((0x209 & (1 << offset)) != 0)) {
        tall = 1;
    }
    return tall;
}

void Ov002_GetDialogButtonSize(Ov002DialogButton *button, s32 *width, s32 *height) {
    *width = isWide(button) ? 48 : 32;
    *height = isTall(button) ? 32 : 24;
}
