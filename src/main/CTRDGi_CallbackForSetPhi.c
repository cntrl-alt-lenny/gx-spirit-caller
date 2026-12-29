/* CTRDGi_CallbackForSetPhi: clear global int. */

#include "game/cartridge_slot.h"

extern int data_021a9940;

void CTRDGi_CallbackForSetPhi(void) {
    data_021a9940 = 0;
}
