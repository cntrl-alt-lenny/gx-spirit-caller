typedef unsigned short u16;
struct Self { u16 id; u16 player:1; u16 slot:5; u16 rest:10; };
extern int Ov002_CanTribute(int, int, int);
extern int Ov002_CountFreeMonsterZonesFor(int unused_a, int b);
extern int Ov002_IsZoneUsable(int, int);
extern int Ov002_CanSpecialSummon(int a);
extern int Ov002_CountListableCards(int player, int arg1, int arg2);
extern char data_ov002_022cf178[];
extern char data_ov002_022cf16c[];
int func_ov002_0220a328(struct Self *self) {
    unsigned int i;
    if (!Ov002_CanTribute(self->player, self->player, self->slot)) return 0;
    if (!Ov002_CountFreeMonsterZonesFor((int)self, self->player)) {
        if (!Ov002_IsZoneUsable(self->player, self->slot)) return 0;
    }
    if (!Ov002_CanSpecialSummon(self->player)) return 0;
    i = 0;
    if (*(unsigned int *)(data_ov002_022cf178 + (self->player & 1) * 0x868) > i) do {
        if (Ov002_CountListableCards(self->player, self->id, i)) return 1;
        i++;
    } while (i < *(unsigned int *)(data_ov002_022cf16c + (self->player & 1) * 0x868 + 0xc));
    return 0;
}



