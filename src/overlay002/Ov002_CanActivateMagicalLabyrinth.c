/* Ov002_CanActivateMagicalLabyrinth: derive bit0/field[5:1] from self+0x2's u16 to
 * resolve an id via Ov002_GetEquippedSlot(bit0, field); split the id into
 * (lo,hi) bytes; player = bit0 ^ bit14 (a THIRD bit of the same u16) is
 * used for the rest of the gate chain (Ov002_CanTribute,
 * Ov002_CountFreeMonsterZonesUncapped/Ov002_IsZoneUsable
 * alternation, Ov002_CanSpecialSummon), finishing on a per-player count-table nonzero
 * test.
 */
extern int Ov002_GetEquippedSlot(int player, int slot);
extern int Ov002_CanTribute(int self, int player, int slot);
extern int Ov002_CountFreeMonsterZonesUncapped(int self);
extern int Ov002_IsZoneUsable(int side, int slot);
extern int Ov002_CanSpecialSummon(int a);
extern char data_ov002_022cf17c[];

struct SelfFlags {
    unsigned short bit0 : 1;
    unsigned short field : 5;
    unsigned short : 8;
    unsigned short bit14 : 1;
    unsigned short : 1;
};

int Ov002_CanActivateMagicalLabyrinth(void *self) {
    struct SelfFlags *flags = (struct SelfFlags *)((char *)self + 2);
    int player = flags->bit0 ^ flags->bit14;
    int id = Ov002_GetEquippedSlot(flags->bit0, flags->field);
    int lo, hi;

    if (id == 0xffff)
        return 0;
    lo = id & 0xff;
    hi = (id >> 8) & 0xff;

    if (Ov002_CanTribute(player, lo, hi) == 0)
        return 0;

    if (Ov002_CountFreeMonsterZonesUncapped(player) != 0)
        goto cont;
    if (lo != player)
        goto fail;
    if (Ov002_IsZoneUsable(lo, hi) != 0)
        goto cont;
fail:
    return 0;
cont:
    if (Ov002_CanSpecialSummon(player) == 0)
        return 0;

    return *(int *)(data_ov002_022cf17c + (player & 1) * 0x868) != 0;
}
