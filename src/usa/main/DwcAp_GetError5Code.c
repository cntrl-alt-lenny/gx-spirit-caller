#include "../game/dwc_session.h"

int DwcAp_GetError5Code(DwcApContext *context) {
    return (context->unk0b == 0) ? (int)0xffff3c4d : (int)0xffff3865;
}
