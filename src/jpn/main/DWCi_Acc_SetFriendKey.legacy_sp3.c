/* DWCi_Acc_SetFriendKey: store a 64-bit friend key in an entry. */
#include "../game/dwc_account.h"
#include "game/friend.h"

void DWCi_Acc_SetFriendKey(DwcRecord *entry, unsigned long long key) {
    entry->low = (unsigned int)key;
    entry->high = (unsigned int)(key >> 32);
}
