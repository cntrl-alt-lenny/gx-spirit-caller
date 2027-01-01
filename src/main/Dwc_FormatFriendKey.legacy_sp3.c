/* Writes a friend key as 12 digits; `text` has room for 13 characters. */
#include "game/dwc_service_data.h"
#include "game/dwc_account.h"

extern int OS_SNPrintf(char *dst, unsigned int size, const char *format, ...);
void Dwc_FormatFriendKey(unsigned long long key, void *text){
    OS_SNPrintf(text, 13, gDwcFriendKeyFormat, key);
}
