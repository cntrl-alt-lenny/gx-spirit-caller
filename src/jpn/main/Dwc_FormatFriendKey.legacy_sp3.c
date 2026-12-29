/* Dwc_FormatFriendKey: arg-shuffle forward — OS_SNPrintf(a2, 13, &table, a0, a1)
 * with a1 spilled as the 5th (stack) arg. legacy_sp3 tier (1.2/sp4). */
#include "../game/dwc_service_data.h"
#include "../game/dwc_account.h"

extern int OS_SNPrintf(char *dst, unsigned int size, const char *format, ...);
void Dwc_FormatFriendKey(unsigned long long key, void *text){
    OS_SNPrintf(text, 13, gDwcFriendKeyFormat, key);
}
