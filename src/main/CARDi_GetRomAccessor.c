/* CARDi_GetRomAccessor: return &CARDi_ReadCard (function pointer). */

extern void CARDi_ReadCard(void *req);

void *CARDi_GetRomAccessor(void) {
    return (void *)CARDi_ReadCard;
}
