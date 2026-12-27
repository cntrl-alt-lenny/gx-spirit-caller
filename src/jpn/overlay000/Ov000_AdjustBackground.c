/* Two pictures that stand for others: picture 0xf has its variant from SysWork_GetBackgroundVariant, and the
 * variants 2 and 3 of picture 0x32 are pictures of their own. */
#include "../game/ov000_story.h"

void Ov000_AdjustBackground(int *variant, int *picture, int *partOfDay) {
    switch (*picture) {
    case 0xf:
        *variant = SysWork_GetBackgroundVariant() + 1;
        break;
    case 0x32:
        switch (*variant) {
        case 2:
            *picture = 0x39;
            break;
        case 3:
            *picture = 0x41;
            break;
        }
        break;
    }
}
