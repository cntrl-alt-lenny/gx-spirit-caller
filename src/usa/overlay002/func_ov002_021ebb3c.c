typedef struct {
    unsigned short id;
    unsigned short player : 1;
    unsigned short pad : 5;
    unsigned short kind : 6;
    unsigned short rest : 4;
} Self;
extern char data_ov002_022cf0c4[];
extern int Card_IsNinja(int id);
extern int Ov002_GetSlotCardId(int a, int b);
extern int Ov002_SlotMatchesCardId(int a, int b, int c);
extern int Ov002_IsZoneUsable(int a, int b);
extern int Ov002_CountFreeMonsterZones(int arg0);
extern int Ov002_CanTribute(int a, int b, int c);
int func_ov002_021ebb3c(Self *self, int player, int idx) {
    if (self->kind == 0x23) return 1;
    if (Ov002_CanTribute(self->player, player, idx) == 0) return 0;
    int off = idx * 0x14;
    int poff = (player & 1) * 0x868;
    char *row = data_ov002_022cf0c4 + poff;
    if (*(unsigned short *)(off + row) == 0) return 0;
    if (Ov002_CountFreeMonsterZones(self->player) == 0) {
        if (self->player != player) return 0;
        if (Ov002_IsZoneUsable(player, idx) == 0) return 0;
    }
    switch (self->id) {
    case 0x12c5: return Ov002_SlotMatchesCardId(player, idx, 0xfe0);
    case 0x167d: return Ov002_SlotMatchesCardId(player, idx, 0xfc9);
    case 0x1768: return Card_IsNinja(Ov002_GetSlotCardId(player, idx));
    default: return 1;
    }
}


