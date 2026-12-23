typedef unsigned short u16;
struct Self { char pad[8]; u16 value; };
struct Card { unsigned int id : 13; unsigned int rest : 19; };
struct Slot { struct Card card; char pad[0x10]; };
struct Player { char pad[0x30]; struct Slot slots[5]; char pad2[0x868 - 0x30 - 5 * 0x14]; };
struct Flag { u16 value; char pad[0x12]; };
struct FlagRow { struct Flag slots[5]; char pad[0x868 - 5 * 0x14]; };
extern struct Player data_ov002_022cf16c[2];
extern struct FlagRow data_ov002_022cf1a4[2];
/* no parameter list: only r0 and r1 are set up for this call */
extern int func_ov002_021c84e0();

int func_ov002_021eddec(struct Self *self, int player, int idx) {
    int n;
    if (idx >= 5)
        return 0;
    if (data_ov002_022cf16c[player & 1].slots[idx].card.id == 0)
        return 0;
    if (data_ov002_022cf1a4[player & 1].slots[idx].value == 0)
        return 0;
    if (self->value != 0) {
        n = func_ov002_021c84e0(player, idx);
        if (n > 6)
            n = 6;
        return self->value == n;
    }
    return 1;
}
