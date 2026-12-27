/* Ov002_FitsSlotDoubleSnare: resolve an id via Ov002_GetSlotCardId(player,idx),
 * guard on the per-player d0570-style head table (cf0c4, stride 0x868/20),
 * feed the id through func_ov002_021b7ad8 and Card_IsMonster; the
 * Card_IsMonster result must agree with (idx < 5) to continue, then a
 * chain of self/player/idx gate checks (021c1e10, 021c1d64, 021c1fa4).
 */
extern int Ov002_GetSlotCardId(int player, int slot);
extern int func_ov002_021b7ad8(int id);
extern int Card_IsMonster(int id);
extern int func_ov002_021c1e10(void *card, int side, int slot);
extern int func_ov002_021c1d64(void *self, int player, int idx);
extern int func_ov002_021c1fa4(void *card, int side, int slot, int check);
extern char data_ov002_022cf0c4[];

int Ov002_FitsSlotDoubleSnare(void *self, int player, int idx) {
    int id = Ov002_GetSlotCardId(player, idx);

    if (id == 0)
        return 0;
    if (*(unsigned short *)(data_ov002_022cf0c4 + (player & 1) * 0x868 + idx * 20) == 0)
        return 0;
    if (func_ov002_021b7ad8(id) == 0)
        return 0;

    if (Card_IsMonster(id) != 0) {
        if (idx >= 5)
            return 0;
    } else {
        if (idx < 5)
            return 0;
    }

    if (func_ov002_021c1e10(self, player, idx) == 0)
        return 0;
    if (func_ov002_021c1d64(self, player, idx) != 0)
        return 0;

    return func_ov002_021c1fa4(self, player, idx, 1) != 0;
}
