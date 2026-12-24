extern char data_ov002_022cf1a4[];
extern int Ov002_GetSlotCardId(int player, int index);
/* This caller passes the card ID in r0; the current C callee ignores it. */
extern int Card_IsLvMonster(int unused0);
extern int func_0202f620(int id, int *out);
extern int func_ov002_021c23ac(int player, int index);
extern int Ov002_CountFreeMonsterZones(int arg0);
extern int Ov002_IsZoneUsable(int player, int index);
struct Self { unsigned short f0; unsigned short side:1; unsigned short pad:5; unsigned short kind:6; };
int Ov002_FitsSlotLevelUp(struct Self *self, int player, int idx) {
    int id = Ov002_GetSlotCardId(player, idx);
    if (self->kind == 0x23) return 1;
    if (id == 0) return 0;
    if (idx >= 5) return 0;
    if (self->side != player) return 0;
    if (*(unsigned short *)(data_ov002_022cf1a4 + (player & 1)*0x868 + idx*20) == 0) return 0;
    if (Card_IsLvMonster(id) == 0) return 0;
    if (func_0202f620(id, 0) == 0) return 0;
    if (func_ov002_021c23ac(player, idx) == 0) return 0;
    if (Ov002_CountFreeMonsterZones(self->side) == 0) {
        if (Ov002_IsZoneUsable(player, idx) == 0) return 0;
    }
    return 1;
}

