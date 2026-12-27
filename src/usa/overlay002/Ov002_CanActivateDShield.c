/* For the Destiny Hero slot, the first halfword tested must be zero and the next nonzero. */
typedef struct {
    unsigned short f0;
    unsigned short b0 : 1;
    unsigned short    : 5;
    unsigned short kind : 6;
} SelfCc98;

extern char gOv002_Battle[];
extern unsigned short data_ov002_022cf0c2[];
extern unsigned short data_ov002_022cf0c4[];
extern int Ov002_GetSlotCardId(int player, int slot);
extern int Card_IsDestinyHero(int id);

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
