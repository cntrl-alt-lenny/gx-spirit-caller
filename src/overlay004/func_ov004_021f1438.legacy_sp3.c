#include "ov004_setup_address.h"
#include "ov004_setup_profile.h"

/* Whether an item can be chosen with the settings as they are. */
extern BOOL func_ov004_021f13a4(int item);
/* Draws the frame of an item: its kind, 0 idle, 1 lit or 2 grey, and its row. */
extern void func_ov004_021f1280(int kind, int look, int row);

/* Draws the frame of one item of the list; a choice between yes and no has
 * two. */
void func_ov004_021f1438(int item, int row) {
    WifiProfile *profile = func_ov004_021f8b00();
    int kind;
    int look;
    int otherKind;
    int otherLook;

    switch (item) {
    case 0:
    case 1:
        kind = 0;
        look = 0;
        if (!func_ov004_021f13a4(0)) {
            look = 2;
        }
        break;
    case 2:
        look = otherLook = 0;
        if (profile->autoAddress) {
            kind = 1;
            otherKind = 4;
        } else {
            kind = 2;
            otherKind = 3;
        }
        if (data_ov004_02293bd4->addressChoiceLit) {
            look = 1;
        }
        if (data_ov004_02293bd4->addressOtherLit) {
            otherLook = 1;
        }
        func_ov004_021f1280(otherKind, otherLook, row);
        break;
    case 3:
    case 4:
    case 5:
        kind = 0;
        if (profile->autoAddress) {
            look = 2;
        } else {
            look = 0;
        }
        break;
    case 6:
        look = otherLook = 0;
        if (profile->autoDns) {
            kind = 1;
            otherKind = 4;
        } else {
            if (!profile->autoAddress) {
                look = 2;
            }
            kind = 2;
            otherKind = 3;
        }
        if (data_ov004_02293bd4->dnsChoiceLit) {
            look = 1;
        }
        if (data_ov004_02293bd4->dnsOtherLit) {
            otherLook = 1;
        }
        func_ov004_021f1280(otherKind, otherLook, row);
        break;
    case 7:
    case 8:
        kind = 0;
        if (profile->autoDns) {
            look = 2;
        } else {
            look = 0;
        }
        break;
    default:
        kind = 0;
        look = 2;
        break;
    }
    func_ov004_021f1280(kind, look, row);
}
