/* CTRDGi_CallbackForSetPhi: clear global int. */

#include "../game/cartridge_state.h"
#include "../game/cartridge_slot.h"

void CTRDGi_CallbackForSetPhi(void) {
    data_021a9860 = 0;
}
