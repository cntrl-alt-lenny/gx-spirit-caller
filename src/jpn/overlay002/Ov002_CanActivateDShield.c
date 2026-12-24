/* Ov002_CanActivateDShield: gate on self's packed "kind" field (bits [11:6] of the
 * u16 at +2) == 0x12, then on gOv002_Battle.f_4 matching self's bit0
 * flag and f_8==0, then on Card_IsDestinyHero(Ov002_GetSlotCardId(f_4,f_20))
 * being nonzero; finally checks the per-(f_4&1)-row, f_20-indexed cf0c2/cf0c4
 * sub-slot pair (20-byte stride), matching the established
 * data_ov002_022cf0c2 / data_ov002_022cf0c4 accessor idiom (Ov002_FitsSlotAcidTrapHole etc). */
typedef struct {
    unsigned short f0;
    unsigned short b0 : 1;
    unsigned short    : 5;
    unsigned short kind : 6;
} SelfCc98;

extern char gOv002_Battle[];
extern unsigned short data_ov002_022cf0c2[];
extern unsigned short data_ov002_022cf0c4[];
extern int Ov002_GetSlotCardId(int player, int kind);
extern int Card_IsDestinyHero(int a0);

int Ov002_CanActivateDShield(SelfCc98 *self) {
    int f4, f20, rowOff;

    if (self->kind != 0x12)
        goto ret0;

    f4 = *(int *)(gOv002_Battle + 4);
    f20 = *(int *)(gOv002_Battle + 0x20);
    if (f4 != self->b0 || *(int *)(gOv002_Battle + 8) != 0)
        goto ret0;

    if (Card_IsDestinyHero(Ov002_GetSlotCardId(f4, f20)) == 0)
        goto ret0;

    rowOff = (f4 & 1) * 0x868;
    if (*(unsigned short *)((char *)data_ov002_022cf0c2 + rowOff + f20 * 20) != 0)
        goto ret0;
    if (*(unsigned short *)((char *)data_ov002_022cf0c4 + rowOff + f20 * 20) != 0)
        return 1;

ret0:
    return 0;
}
