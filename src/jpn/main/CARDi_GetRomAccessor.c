/* CARDi_GetRomAccessor: return &CARDi_ReadCard (function pointer). */

#include "../game/card_service.h"

struct CardRomReader;

void *CARDi_GetRomAccessor(void) {
    return (void *)CARDi_ReadCard;
}
