#include "../game/ov002_battle.h"

enum { ATTR_WATER = 3 };

extern int Ov002_GetSlotCardId(int player, int slot);
extern int Card_CannotChangeControl(int id);
extern int Ov002_CountFaceUpMonstersOfAttribute(int player, int attr);

/* An active card that can never change control, or one of three that cannot while a face-up WATER monster is
 * on either side. */
int Ov002_IsControlChangeBlocked(int player, int slot) {
    if (EFFECT_ACTIVE(SLOT(player, slot).active, SLOT(player, slot).flags)) {
        int id = Ov002_GetSlotCardId(player, slot);
        if (Card_CannotChangeControl(id) != 0) {
            return 1;
        }
        if (id == 0x17e4 || id == 0x1826 || id == 0x1860) {
            if (Ov002_CountFaceUpMonstersOfAttribute(player, ATTR_WATER) != 0 ||
                    Ov002_CountFaceUpMonstersOfAttribute(1 - player, ATTR_WATER) != 0) {
                return 1;
            }
        }
    }
    return 0;
}
