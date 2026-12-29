/* CTRDGi_CallbackForSetPhi: clear global int. */

#include "../game/cartridge_slot.h"

extern int data_021a9860;

void CTRDGi_CallbackForSetPhi(void) {
    data_021a9860 = 0;
}
