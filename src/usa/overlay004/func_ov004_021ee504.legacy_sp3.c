#include "ov004_wifi.h"

/* What the keyboard types besides characters and TYPED_DELETE. */
enum {
    TYPED_NOTHING = 0,
    TYPED_CANCEL = 0x82,
    TYPED_ENTER = 0x83,
    TYPED_SPACE_GLYPH = 0xe01d
};

/* Takes what the keyboard typed. */
void func_ov004_021ee504(void) {
    int typed = func_ov004_021e5994();

    switch (typed) {
    case TYPED_NOTHING:
        break;
    case TYPED_DELETE:
        if (data_ov004_02293958->length == 0) {
            break;
        }
        func_ov004_021f8988(3);
        data_ov004_02293958->length--;
        data_ov004_02293958->text[data_ov004_02293958->length] = 0;
        if (data_ov004_02293958->length == 0) {
            func_ov004_021e5980(FALSE);
        }
        func_ov004_021e596c(TRUE);
        break;
    case TYPED_CANCEL:
        func_ov004_021f8988(7);
        data_ov004_02293958->outcome = 0;
        func_ov004_021e7744(func_ov004_021ee4dc);
        return;
    case TYPED_ENTER:
        if (func_ov004_021ede84()) {
            func_ov004_021f8988(6);
            data_ov004_02293958->outcome = 1;
        } else {
            data_ov004_02293958->outcome = 2;
            func_ov004_021f8988(9);
        }
        data_ov004_02293958->cursor->attr01 =
            data_ov004_02293958->cursor->attr01 & ~UI_OAM_MODE_MASK | UI_OAM_HIDDEN;
        func_ov004_021e7744(func_ov004_021ee4dc);
        return;
    case TYPED_SPACE_GLYPH:
    default:
        if (data_ov004_02293958->length == TEXT_MAX) {
            break;
        }
        func_ov004_021f8988(1);
        data_ov004_02293958->text[data_ov004_02293958->length] = typed;
        data_ov004_02293958->length++;
        func_ov004_021e5980(TRUE);
        if (data_ov004_02293958->length == TEXT_MAX) {
            func_ov004_021e596c(FALSE);
        }
        break;
    }
    func_ov004_021ee1b4();
    func_ov004_021ee138();
}
