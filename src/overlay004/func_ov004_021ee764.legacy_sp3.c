#include "ov004_setup_text.h"

/* What the keyboard types besides characters. */
enum {
    TYPED_NOTHING = 0,
    TYPED_DELETE = 0x80,
    TYPED_CANCEL = 0x82,
    TYPED_ENTER = 0x83,
    TYPED_SPACE_GLYPH = 0xe01d
};

/* The character typed on the keyboard; whether it may delete and type. */
extern int func_ov004_021e5ba8(void);
extern void func_ov004_021e5b94(BOOL canDelete);
extern void func_ov004_021e5b80(BOOL canType);

/* Draws the cursor and the text. */
extern void func_ov004_021ee398(void);
extern void func_ov004_021ee414(void);
extern void func_ov004_021ee73c(void);

/* Takes what the keyboard typed. */
void func_ov004_021ee764(void) {
    int typed = func_ov004_021e5ba8();

    switch (typed) {
    case TYPED_NOTHING:
        break;
    case TYPED_DELETE:
        if (data_ov004_02293bb8->length == 0) {
            break;
        }
        func_ov004_021f8be8(3);
        data_ov004_02293bb8->length--;
        data_ov004_02293bb8->text[data_ov004_02293bb8->length] = 0;
        if (data_ov004_02293bb8->length == 0) {
            func_ov004_021e5b94(FALSE);
        }
        func_ov004_021e5b80(TRUE);
        break;
    case TYPED_CANCEL:
        func_ov004_021f8be8(7);
        data_ov004_02293bb8->outcome = 0;
        func_ov004_021e7958(func_ov004_021ee73c);
        return;
    case TYPED_ENTER:
        if (func_ov004_021ee0e4()) {
            func_ov004_021f8be8(6);
            data_ov004_02293bb8->outcome = 1;
        } else {
            data_ov004_02293bb8->outcome = 2;
            func_ov004_021f8be8(9);
        }
        data_ov004_02293bb8->cursor->attr01 =
            data_ov004_02293bb8->cursor->attr01 & ~UI_OAM_MODE_MASK | UI_OAM_HIDDEN;
        func_ov004_021e7958(func_ov004_021ee73c);
        return;
    case TYPED_SPACE_GLYPH:
    default:
        if (data_ov004_02293bb8->length == TEXT_MAX) {
            break;
        }
        func_ov004_021f8be8(1);
        data_ov004_02293bb8->text[data_ov004_02293bb8->length] = typed;
        data_ov004_02293bb8->length++;
        func_ov004_021e5b94(TRUE);
        if (data_ov004_02293bb8->length == TEXT_MAX) {
            func_ov004_021e5b80(FALSE);
        }
        break;
    }
    func_ov004_021ee414();
    func_ov004_021ee398();
}
