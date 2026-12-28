/* CARDi_GetRomAccessor: return &CARDi_ReadCard (function pointer). */

struct CardRomReader;
extern void CARDi_ReadCard(struct CardRomReader *reader);

void *CARDi_GetRomAccessor(void) {
    return (void *)CARDi_ReadCard;
}
